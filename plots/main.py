import tkinter as tk
import pandas as pd
from tkinter import filedialog
import matplotlib.pyplot as plt
from matplotlib.widgets import Slider
from matplotlib.figure import Figure
from matplotlib.backends.backend_tkagg import FigureCanvasTkAgg
import os

class App:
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
        self.root.after(100, self._load_path)

        self.x = None
        self.y = None
        self.z = None
        self.clock = None
        self.data = None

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

    def _on_key(self, event):
        if event.key == 'right':
            self.position_slider.set_val(
                min(
                    self.position_slider.val + 0.3,
                    self.position_slider.valmax
                )
            )
        elif event.key == 'left':
            self.position_slider.set_val(
                max(
                    self.position_slider.val - 0.3,
                    self.position_slider.valmin
                )
            )
        elif event.key == 'up':
            self.window_slider.set_val(
                min(self.window_slider.val + 0.3,
                    self.window_slider.valmax)
            )
        elif event.key == 'down':
            self.window_slider.set_val(
                max(
                    self.window_slider.val - 0.3,
                    self.window_slider.valmin)
            )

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

        self.directory = path
        self._refresh_list()

    def _load(self, path):
        self.df = pd.read_csv(path, skiprows=2)

        self.ax.cla()

        self.x = self.df.iloc[:, 0]
        self.y = self.df.iloc[:, 1]
        self.z = self.df.iloc[:, 2]

        self.clock = self.ax.plot(self.x, self.y)
        self.data = self.ax.plot(self.x, self.z)

        self.ax.set_xlim(min(self.x), max(self.x))
        self.ax.set_ylim(min(self.y) * 0.9, max(self.y) * 1.1)

        self.fig.canvas.draw_idle()
    
    def _on_double_click(self, event):
        """Enter a folder when double-clicked."""
        widget = event.widget
        index = int(widget.curselection()[0])
        value = widget.get(index)

        self._load(os.path.join(self.directory, value))

    def run(self):
        self.root.mainloop()

if __name__=="__main__":
    app = App()

    app.run()
