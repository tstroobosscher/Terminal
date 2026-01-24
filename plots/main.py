import tkinter as tk
import pandas as pd
from tkinter import filedialog, simpledialog
import matplotlib.pyplot as plt
from matplotlib.widgets import Slider
from matplotlib.figure import Figure
from matplotlib.backends.backend_tkagg import FigureCanvasTkAgg
import os
import json

class App:
    WINDOW_STEP = 0.3
    POS_STEP = 0.7

    def __init__(self):
        self.root = tk.Tk()
        self.root.title("Matplotlib Menu Widget")

        self.menu_bar = tk.Menu(self.root)
        self.plot_menu = tk.Menu(self.menu_bar, tearoff=0)

        self.file_menu = tk.Menu(self.menu_bar, tearoff=0)

        self.menu_bar = tk.Menu(self.root)
        self.menu_bar.add_cascade(label="File", menu=self.file_menu)
        self.menu_bar.add_cascade(label="Plot", menu=self.plot_menu)

        self.fig = Figure(figsize=(10, 8), dpi=100)
        self.ax = self.fig.add_subplot(111)

        self.fig.subplots_adjust(bottom=0.25)  # Make room for the slider

        self.ax.set_title("Use the slider to scroll through data")

        self.position_slider_axes = self.fig.add_axes([0.2, 0.1, 0.6, 0.03])
        self.position_slider = Slider(
            ax=self.position_slider_axes,
            label='POS%',
            valmin=0,
            valmax=100,
            valinit=0,
        )

        self.window_slider_axes = self.fig.add_axes([0.2, 0.05, 0.6, 0.03])
        self.window_slider = Slider(
            ax=self.window_slider_axes,
            label='WND%',
            valmin=1,
            valmax=100,
            valinit=100,
        )

        # Register the update function with the slider
        self.position_slider.on_changed(self._update)
        self.window_slider.on_changed(self._update)

        self.fig.canvas.mpl_connect('key_press_event', self._on_key) # Bind keyboard
        self.fig.canvas.mpl_connect('button_press_event', self._on_click)

        self.canvas = FigureCanvasTkAgg(self.fig, master=self.root)

        self.canvas_widget = self.canvas.get_tk_widget()
        self.canvas_widget.pack(side=tk.RIGHT, fill=tk.BOTH, expand=True)

        self.container = tk.Frame(self.root, width=200)
        self.container.pack(fill="y", side=tk.LEFT, expand=False)
        self.container.pack_propagate(False)

        self.listbox = tk.Listbox(self.container)
        self.listbox.pack(padx=10, pady=5, fill=tk.BOTH, expand=True)

        self.listbox.bind('<Double-1>', self._on_double_click)

        self.root.config(menu=self.menu_bar)

        self.directory = None
        self.filename = None
        self.root.after(100, self._load_path)

        self.x = None
        self.y = None
        self.z = None
        self.clock = None
        self.data = None

        self.text_annotations = list()
        self.index_annotations = list()

    def _on_pick(self, event):
        event.canvas.handled = True
        print(event)

    def _on_click(self, event):
        if event.inaxes != self.ax:
            return

        x = event.xdata
        y = event.ydata

        if event.button == 1:
            annos = [anno for anno in self.text_annotations if anno.contains(event)[0]]

            if len(annos) > 0:
                for anno in annos:
                    anno.remove()
                    self.text_annotations.remove(anno)

                self.fig.canvas.draw_idle()
                self._save_annotations()
                return

            annos = [anno for anno in self.index_annotations if anno.contains(event)[0]]
            if len(annos) > 0:
                return

            self.index_annotations.append(self.ax.annotate(
                str(len(self.index_annotations)),
                xy = (x,y),
                xycoords='data',
                ha='center',
                va='center',
                picker=5,
            ))

            self.fig.canvas.draw_idle()
            self._save_annotations()
        elif event.button == 3:
            text = simpledialog.askstring("Input", "Enter annotation:")

            if text == "":
                return

            self.text_annotations.append(self.ax.annotate(
                text,
                xy = (x,y),
                xycoords='data',
                ha='center',
                va='center',
            ))

            self.fig.canvas.draw_idle()
            self._save_annotations()

    def _update(self, val):
        pos = self.position_slider.val/100.0
        size = self.window_slider.val/100.0
        _range = max(self.x) - min(self.x)
        base = min(self.x) + pos * max(self.x)

        # Update the X-axis limits based on slider position
        if self.x is not None:
            self.ax.set_xlim(
                base,
                base + (_range * size)
            )

        self.fig.canvas.draw_idle()

    def _pos_step(self):
        window_range = self.window_slider.valmax - self.window_slider.valmin
        window_percent = self.window_slider.val / 100.0

        return window_percent * App.POS_STEP

    def _on_key(self, event):
        
        if event.key == 'right':
            self.position_slider.set_val(
                min(
                    self.position_slider.val + self._pos_step(),
                    self.position_slider.valmax
                )
            )
        elif event.key == 'left':
            self.position_slider.set_val(
                max(
                    self.position_slider.val - self._pos_step(),
                    self.position_slider.valmin
                )
            )
        elif event.key == 'up':
            self.window_slider.set_val(
                min(self.window_slider.val + App.WINDOW_STEP,
                    self.window_slider.valmax)
            )
        elif event.key == 'down':
            self.window_slider.set_val(
                max(
                    self.window_slider.val - App.WINDOW_STEP,
                    self.window_slider.valmin)
            )
        elif event.key == 'backspace':
            if len(self.index_annotations) == 0:
                return

            self.index_annotations[-1].remove()
            self.index_annotations.pop()
            self.fig.canvas.draw_idle()
            self._save_annotations()

    def _save_annotations(self):
        if self.filename == None:
            return

        data = {}
        data["index"] = []

        for anno in self.index_annotations:
            data["index"].append(anno.xy)

        data["text"] = []

        for anno in self.text_annotations:
            data["text"].append({"coords": anno.xy, "text": anno.get_text()})

        base, ext = os.path.splitext(self.filename)

        with open(os.path.join(self.directory, base + ".json"), "w") as _file:
            json.dump(data, _file, indent=4)

    def _load_annotations(self):
        data = {}

        base, ext = os.path.splitext(self.filename)

        try:
            with open(os.path.join(self.directory, base + ".json"), "r") as _file:
                data = json.load(_file)
        except FileNotFoundError:
            return None

        return data

    def _refresh_list(self):
        self.listbox.delete(0, tk.END)
        
        try:
            # Sort so folders appear first
            items = sorted(os.listdir(self.directory), key=lambda s: s.lower())
            for item in items:
                if not item.endswith(".csv"):
                    continue

                path = os.path.join(self.directory, item)
                if os.path.isdir(path):
                    continue

                self.listbox.insert(tk.END, item)
        except PermissionError:
            self.listbox.insert(tk.END, "permission denied")

    def _load_path(self):
        path = filedialog.askdirectory(
            title="Select Data File on Startup",
        )

        if path == "":
            exit()

        self.directory = path
        self._refresh_list()

    def _load(self, path):
        self.df = pd.read_csv(path, skiprows=2)

        self.index_annotations.clear()
        self.text_annotations.clear()
        self.ax.texts.clear()
        self.ax.cla()

        self.x = self.df.iloc[:, 0] * 1000 * 1000
        self.y = self.df.iloc[:, 1] * 10
        self.z = self.df.iloc[:, 2] * 10

        self.clock = self.ax.plot(self.x, self.y)
        self.data = self.ax.plot(self.x, self.z)

        self.ax.set_xlim(min(self.x), max(self.x))
        self.ax.set_ylim(min(self.y) * 0.9, max(self.y) * 1.1)

        self.ax.set_xlabel("Microseconds")
        self.ax.set_ylabel("Volts")
        self.ax.set_title(path);

        data = self._load_annotations()
        if data is not None:
            try:
                for coords in data["index"]:
                    self.index_annotations.append(self.ax.annotate(
                        str(len(self.index_annotations)),
                        xy = coords,
                        xycoords='data',
                        ha='center',
                        va='center',
                    ))

                for anno in data["text"]:
                    self.text_annotations.append(self.ax.annotate(
                        anno["text"],
                        xy=anno["coords"],
                        xycoords='data',
                        ha='center',
                        va='center',
                    ))
            except KeyError as e:
                print(e)
                pass


        self.fig.canvas.draw_idle()
    
    def _on_double_click(self, event):
        """Enter a folder when double-clicked."""
        widget = event.widget
        index = int(widget.curselection()[0])
        value = widget.get(index)

        self.filename = value
        self._load(os.path.join(self.directory, self.filename))

    def run(self):
        self.root.mainloop()

if __name__=="__main__":
    app = App()

    app.run()
