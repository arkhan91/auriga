
import tkinter as tk
from tkinter import ttk
import json

def setup_gui():
    """
    Initializes the main window and sets up all GUI components.
    This function creates the root window, sets its title and size, and calls functions to add various parts of the GUI.
    """
    root = tk.Tk()
    root.title("SPI Configuration GUI")  # Set the window title.
    root.geometry("700x800")  # Set the size of the window.

    # Variables to hold the configuration settings.
    frame_size_var = tk.StringVar(value='32')  # Default frame size.
    integrity_var = tk.StringVar(value='CRC')  # Default integrity check setting.
    entries = {}  # Dictionary to store entry widgets for configuration values.

    # Call functions to set up different sections of the GUI.
    setup_general_settings(root, frame_size_var)
    canvas = setup_canvas(root)  # Visualization area for MOSI frame.
    setup_mosi_configuration(root, entries, integrity_var, canvas, frame_size_var)
    setup_buttons(root, canvas, frame_size_var, entries, integrity_var)

    return root

def setup_general_settings(root, frame_size_var):
    """
    Sets up general settings for the SPI configuration including the frame size selection.
    It creates a labeled frame within the root window and adds a ComboBox for selecting the frame size.
    """
    # Create a frame to hold general settings controls.
    general_frame = ttk.LabelFrame(root, text='SPI General Settings', padding=(20, 10))
    general_frame.pack(fill='x', expand=True, padx=10, pady=10)

    # Add a label and a combobox for selecting frame size.
    ttk.Label(general_frame, text="Frame Size:").grid(row=0, column=0, padx=5, pady=5)
    frame_size_dropdown = ttk.Combobox(general_frame, textvariable=frame_size_var,
                                       values=["8", "16", "32", "48", "64"], state="readonly")
    frame_size_dropdown.grid(row=0, column=1, padx=5, pady=5)
    frame_size_dropdown.bind("<<ComboboxSelected>>", lambda e: update_frame_visual(canvas, frame_size_var, entries))

def setup_canvas(root):
    """
    Creates a canvas in the root window for visualizing the MOSI frame.
    The canvas is used to draw the frame representation based on the current configuration.
    """
    canvas = tk.Canvas(root, width=580, height=120)
    canvas.pack(padx=10, pady=20, fill='both', expand=True)
    return canvas


def setup_mosi_configuration(root, entries, integrity_var, canvas, frame_size_var):
    """
    Sets up the configuration inputs for the MOSI frame including Address, R/W Bit, and Data.
    It creates a labeled frame and adds entry fields for each parameter, with dynamic handling for additional parameters like CRC and Parity.
    """
    # Create a frame to hold MOSI configuration controls.
    mosi_frame = ttk.LabelFrame(root, text='MOSI Configuration', padding=(20, 10))
    mosi_frame.pack(fill='x', expand=True, padx=10, pady=10)

    # Dictionary defining label text and color for each configuration option.
    labels = {
        "Address": ("blue", "Address Index (start , end)"),
        "R/W Bit": ("red", "R/W Bit Position"),
        "Data": ("green", "Data Index (start , end)")
    }
    row = 0  # Start from the first row.
    for key, (color, label) in labels.items():
        ttk.Label(mosi_frame, text=f"{label}:").grid(row=row, column=0, padx=5, pady=5)
        start_entry = ttk.Entry(mosi_frame, width=10)
        start_entry.grid(row=row, column=1, padx=5, pady=5)
        entries[key] = {'Start': start_entry, 'Color': color}  # Store entries for later use.

        if key != "R/W Bit":  # Add an end entry for Address and Data.
            end_entry = ttk.Entry(mosi_frame, width=10)
            end_entry.grid(row=row, column=2, padx=5, pady=5)
            entries[key]['End'] = end_entry
        row += 1  # Move to the next row for the next set of controls.

    # Setup additional options based on the integrity check selection.
    setup_integrity_options(mosi_frame, row, entries, integrity_var, canvas, frame_size_var)


def setup_integrity_options(frame, start_row, entries, integrity_var, canvas, frame_size_var):
    """
    Adds options for selecting the integrity check method (None, Parity, CRC).
    Depending on the selection, additional fields for configuring the selected method are dynamically displayed or hidden.
    """
    # Add a label and combobox for selecting the integrity check type.
    ttk.Label(frame, text="Integrity Check:").grid(row=start_row, column=0, padx=5, pady=5)
    integrity_option = ttk.Combobox(frame, textvariable=integrity_var, values=["None", "Parity", "CRC"], state="readonly")
    integrity_option.grid(row=start_row, column=1, padx=5, pady=5)
    integrity_option.bind("<<ComboboxSelected>>", lambda e: enable_disable_fields(entries, integrity_var, canvas, frame_size_var))


def setup_buttons(root, canvas, frame_size_var, entries, integrity_var):
    """
    Sets up buttons for generating JSON configurations and resetting to default settings.
    """
    ttk.Button(root, text="Generate JSON", command=lambda: generate_json(entries)).pack(pady=10)
    ttk.Button(root, text="Set Default Values", command=lambda: set_defaults(entries, frame_size_var, integrity_var, canvas)).pack(pady=10)
    ttk.Button(root, text="Display Frame", command=lambda: update_frame_visual(canvas, frame_size_var, entries)).pack(pady=10)


def set_defaults(entries, frame_size_var, integrity_var, canvas):
    """
    Resets all configuration fields to default values and updates the visualization.
    """
    frame_size_var.set('32')
    integrity_var.set('CRC')
    for key, info in entries.items():
        info['Start'].delete(0, tk.END)
        info['Start'].insert(0, '0')
        if 'End' in info:
            info['End'].delete(0, tk.END)
            info['End'].insert(0, '10')
    if 'Parity' in entries:
        info['Position'].delete(0, tk.END)
    if 'CRC' in entries:
        entries['CRC']['Start Value'].delete(0, tk.END)
        entries['CRC']['Polynomial'].delete(0, tk.END)
        entries['CRC']['Index (start , end)'].delete(0, tk.END)

    update_frame_visual(canvas, frame_size_var, entries)

def update_frame_visual(canvas, frame_size_var, entries):
    """
    Redraws the MOSI frame visualization on the canvas based on current entries and the selected frame size.
    This function adds labels for each bit and indices from MSB to LSB above the MOSI frame.
    """
    canvas.delete("all")
    total_bits = int(frame_size_var.get())
    canvas_width = canvas.winfo_width() - 20
    bit_width = canvas_width / total_bits

    # Draw the base rectangle for the MOSI frame
    canvas.create_rectangle(10, 70, canvas_width + 10, 120, outline="#000", fill="#ddd")

    # Draw labels and lines for each bit
    for i in range(total_bits):
        x = 10 + i * bit_width
        # Draw border lines for each bit with visible separation
        canvas.create_line(x, 70, x, 120, fill="black")
        # Label each bit position above the frame with descending index from MSB to LSB
        if bit_width > 15:  # Only add text labels if there is enough space
            canvas.create_text(x + bit_width / 2, 60, text=str(total_bits - 1 - i), font=("Helvetica", 10))

    used_bits = set()  # Track which bits are used

    # Draw segments for Address, R/W, and Data based on the entries
    #for key, values in entries.items():
    #    if 'Color' in values and 'Start' in values and values['Start'].get().isdigit():
    #        start = int(values['Start'].get())
    #        end = int(values['End'].get()) if 'End' in values and values['End'].get().isdigit() else start
    #        x_start = 10 + start * bit_width
    #        x_end = 10 + (end + 1) * bit_width
    #        canvas.create_rectangle(x_start, 70, x_end, 120, fill=values['Color'], outline="black")
    def draw_segment(start, end, color, label_prefix, reverse_index=False):
        bit_count = end - start + 1
        for i in range(bit_count):
            actual_index = start + i
            x_start = 10 + actual_index * bit_width
            x_end = x_start + bit_width
            label = f"{label_prefix}{bit_count - 1 - i if reverse_index else actual_index}"
            canvas.create_rectangle(x_start, 50, x_end, 100, fill=color, outline=color)
            used_bits.add(actual_index)  # Mark bit as used
            if bit_width > 15:  # Only add text if there's enough space
                canvas.create_text((x_start + x_end) / 2, 75, text=label, fill="white")

    try:
        segments = [
            (int(entries['Address Start Index'].get()), int(entries['Address End Index'].get()), "blue", "A", True),
            (int(entries['R/W Bit Position'].get()), int(entries['R/W Bit Position'].get()), "red", "RW"),
            (int(entries['Data Start Index'].get()), int(entries['Data End Index'].get()), "green", "D", True)
        ]

        if integrity_var.get() == "Parity":
            parity_pos = int(parity_position.get())
            segments.append((parity_pos, parity_pos, "purple", "P"))
        elif integrity_var.get() == "CRC":
            crc_start = int(crc_start_index.get())
            crc_end = int(crc_end_index.get())
            segments.append((crc_start, crc_end, "orange", "CRC", True))

        for seg in segments:
            draw_segment(*seg)

        # Optionally fill unused bits with zero
        for i in range(total_bits):
            if i not in used_bits:
                x_start = 10 + i * bit_width
                x_end = x_start + bit_width
                canvas.create_rectangle(x_start, 50, x_end, 100, fill="#f0f0f0", outline="#f0f0f0")
                if bit_width > 15:
                    canvas.create_text((x_start + x_end) / 2, 75, text="0", fill="black")

    except ValueError:
        canvas.create_text(canvas_width / 2 + 10, 75, text="Invalid input", fill="red")



def generate_json(entries):
    """
    Generates a JSON file from the current configurations set in the GUI.
    """
    # Generate and save JSON based on current configuration.
    data = {key: {'start': ent['Start'].get(), 'end': ent.get('End', ent['Start']).get()} for key, ent in entries.items() if 'Start' in ent}
    with open("config.json", "w") as f:
        json.dump(data, f, indent=4)
    print("Configuration saved to config.json")


def enable_disable_fields(entries, integrity_var, canvas, frame_size_var):
    """
    Enables or disables fields based on the selected integrity check.
    """

    # Enable or disable fields based on the selected integrity check.
    if integrity_var.get() == "Parity":
        entries['Parity']['Position'].config(state='normal')
    elif integrity_var.get() == "CRC":
        entries['CRC']['Crc type'].config(state='normal')
        entries['CRC']['Start Value'].config(state='normal')
        entries['CRC']['Polynomial'].config(state='normal')
        entries['CRC']['Index (start,end)'].config(state='normal')
        
    else:
        if 'Parity' in entries:
            entries['Parity']['Position'].config(state='disabled')
        if 'CRC' in entries:
            entries['CRC']['Crc type'].config(state='disabled')
            entries['CRC']['Start Value'].config(state='disabled')
            entries['CRC']['Polynomial'].config(state='disabled')
            entries['CRC']['Index (start,end)'].config(state='disabled')

if __name__ == "__main__":
    gui = setup_gui()
    gui.mainloop()
