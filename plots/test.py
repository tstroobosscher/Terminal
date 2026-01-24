import tkinter as tk
import os

class CustomFilePicker:
    def __init__(self, root):
        self.root = root
        self.root.title("Custom File Explorer")
        self.current_path = os.getcwd()

        # Path Display
        self.path_label = tk.Label(root, text=self.current_path, fg="blue", wraplength=350)
        self.path_label.pack(pady=5)

        # Listbox for files/folders
        self.listbox = tk.Listbox(root, width=50, height=15)
        self.listbox.pack(padx=10, pady=5)
        self.listbox.bind('<Double-1>', self.on_double_click)

        # Buttons
        btn_frame = tk.Frame(root)
        btn_frame.pack(pady=10)
        
        tk.Button(btn_frame, text="↑ Up One Level", command=self.go_up).pack(side="left", padx=5)
        tk.Button(btn_frame, text="Select File", command=self.confirm_selection).pack(side="left", padx=5)

        self.refresh_list()

    def refresh_list(self):
        """Updates the listbox with files and folders in the current path."""
        self.listbox.delete(0, tk.END)
        self.path_label.config(text=self.current_path)
        
        try:
            # Sort so folders appear first
            items = sorted(os.listdir(self.current_path), key=lambda s: s.lower())
            for item in items:
                prefix = "[Folder] " if os.path.isdir(os.path.join(self.current_path, item)) else "  "
                self.listbox.insert(tk.END, prefix + item)
        except PermissionError:
            self.listbox.insert(tk.END, "!! Permission Denied !!")

    def on_double_click(self, event):
        """Enter a folder when double-clicked."""
        selection = self.listbox.get(self.listbox.curselection())
        item_name = selection.replace("[Folder] ", "").strip()
        new_path = os.path.join(self.current_path, item_name)

        if os.path.isdir(new_path):
            self.current_path = new_path
            self.refresh_list()

    def go_up(self):
        """Move to the parent directory."""
        self.current_path = os.path.dirname(self.current_path)
        self.refresh_list()

    def confirm_selection(self):
        """Print the selected file path."""
        selection = self.listbox.get(tk.ACTIVE)
        full_path = os.path.join(self.current_path, selection.replace("[Folder] ", "").strip())
        print(f"User selected: {full_path}")

if __name__ == "__main__":
    root = tk.Tk()
    app = CustomFilePicker(root)
    root.mainloop()
