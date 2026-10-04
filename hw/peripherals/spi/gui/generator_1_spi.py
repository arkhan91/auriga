import tkinter as tk
from tkinter import ttk
import json

def main():
    root = tk.Tk()
    root.title("SPI Configuration GUI")
    root.geometry("500x800")
    initialize_gui(root)
    root.mainloop()

def initialize_gui(root):
    setup_general_settings(root)
    setup_mosi_configuration(root)
    setup_canvas(root)
    setup_buttons(root)
    
def setup_mosi_configuration(root):
    mosi_frame = ttk.LabelFrame(root, text='MOSI Configuration', padding=(20, 10))
    mosi_frame.pack(fill='x', expand=True, padx=10, pady=10)

    fields = ["Address Start Index", "Address End Index", "R/W Bit Position", "Data Start Index", "Data End Index"]
    entries = {}
    row = 0
    for field in fields:
        label = ttk.Label(mosi_frame, text=f"{field}:")
        label.grid(row=row, column=0, sticky='w', padx=5, pady=5)
        entry = ttk.Entry(mosi_frame, width=10)
        entry.grid(row=row, column=1, sticky='w', padx=5)
        entry.bind('<KeyRelease>', lambda e: update_frame_visual(canvas, frame_size_var, entries))
        entries[field] = entry
        row += 1

def setup_canvas(root):
    canvas = tk.Canvas(root, width=440, height=100)
    canvas.pack(padx=10, pady=20, fill='both', expand=True)
    return canvas

def setup_buttons(root):
    generate_button = ttk.Button(root, text="Generate JSON", command=lambda: generate_json(entries))
    generate_button.pack(pady=10)

    default_button = ttk.Button(root, text="Set Default Values", command=lambda: set_defaults(entries, frame_size_var))
    default_button.pack(pady=10)

def generate_json(entries):
    # Convert current configuration to JSON
    pass

def set_defaults(entries, frame_size_var):
    # Set default values for all entries
    pass



def setup_general_settings(root):
    general_frame = ttk.LabelFrame(root, text='SPI General Settings', padding=(20, 10))
    general_frame.pack(fill='x', expand=True, padx=10, pady=10)

    frame_size_var = tk.StringVar(value='32')
    frame_size_label = ttk.Label(general_frame, text="Frame Size:")
    frame_size_label.grid(row=0, column=0, padx=5, pady=5)

    frame_size_dropdown = ttk.Combobox(general_frame, textvariable=frame_size_var, values=["8", "16", "32", "48", "64"], state="readonly")
    frame_size_dropdown.grid(row=0, column=1, padx=5, pady=5)
    frame_size_dropdown.bind("<<ComboboxSelected>>", lambda e: update_frame_visual(canvas, frame_size_var))
   

# Assuming this is part of your existing function where the GUI is setup
def setup_mosi_frame():
    row = 0
    labels = {
        "Address": "Address Index",
        "R/W Bit": "R/W Bit Position",
        "Data": "Data Index",
        # "CRC": "CRC Index"  # Uncomment or add if CRC is also configurable
    }

    # Adjust grid settings to place Start and End index side by side
    for key, label in labels.items():
        ttk.Label(mosi_frame, text=f"{label}:").grid(row=row, column=0, padx=5, pady=5, sticky='e')
        
        # Start Index
        ttk.Label(mosi_frame, text="Start").grid(row=row, column=1, padx=5, pady=2)
        start_entry = ttk.Entry(mosi_frame, width=10)
        start_entry.grid(row=row, column=2, padx=5, pady=5)
        entries[f"{key} Start Index"] = start_entry

        # End Index - not needed for R/W
        if key != "R/W Bit":
            ttk.Label(mosi_frame, text="End").grid(row=row, column=3, padx=5, pady=2)
            end_entry = ttk.Entry(mosi_frame, width=10)
            end_entry.grid(row=row, column=4, padx=5, pady=5)
            entries[f"{key} End Index"] = end_entry
        
        row += 1

# Add other configuration UI elements as needed

def update_frame_visual():
    canvas.delete("all")
    total_bits = int(frame_size_var.get())
    canvas_width = canvas.winfo_width() - 20  # Dynamically adapt to the current canvas width
    bit_width = canvas_width / total_bits  # Calculate the width of each bit

    # Base frame for the bits, adjusting vertical position to accommodate bit labels
    canvas.create_rectangle(10, 50, 10 + canvas_width, 100, outline="#000", fill="#ddd")

    # Draw border lines and bit index labels above each bit
    for i in range(total_bits):
        x_start = 10 + i * bit_width
        x_end = x_start + bit_width
        # Draw border lines for each bit with visible separation
        canvas.create_line(x_end, 50, x_end, 100, fill="black", width=1)
        # Label each bit position above the frame with descending index from MSB to LSB
        if bit_width > 12:  # Ensure there's enough space to display text
            canvas.create_text((x_start + x_end) / 2, 30, text=str(total_bits - 1 - i), font=("Helvetica", "10"))

    used_bits = set()  # Track which bits are used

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


def set_defaults():
    # Set the frame size to '32'
    frame_size_var.set('32')
    frame_size_dropdown.set('32')  # Ensuring the dropdown is updated if it doesn't automatically

    # Clear and set values for address and data fields
    entries['Address Start Index'].delete(0, tk.END)
    entries['Address Start Index'].insert(0, '0')
    entries['Address End Index'].delete(0, tk.END)
    entries['Address End Index'].insert(0, '9')
    entries['R/W Bit Position'].delete(0, tk.END)
    entries['R/W Bit Position'].insert(0, '10')
    entries['Data Start Index'].delete(0, tk.END)
    entries['Data Start Index'].insert(0, '11')
    entries['Data End Index'].delete(0, tk.END)
    entries['Data End Index'].insert(0, '26')

    # Set CRC details
    integrity_var.set('CRC')  # Select CRC
    crc_type.set('Direct')  # Set CRC Type
    crc_start_value.delete(0, tk.END)
    crc_start_value.insert(0, '111')  # Set CRC Start Value
    crc_polynomial.delete(0, tk.END)
    crc_polynomial.insert(0, '111')  # Set CRC Polynomial
    crc_start_index.delete(0, tk.END)
    crc_start_index.insert(0, '29')  # Set CRC Start Index
    crc_end_index.delete(0, tk.END)
    crc_end_index.insert(0, '31')  # Set CRC End Index

    # Force updates to ensure all UI components reflect the new state
    enable_disable_fields()
    update_frame_visual()
    # Call this setup function in your main GUI setup routine
    setup_mosi_frame()


def enable_disable_fields(*args):
    selected_option = integrity_var.get()
    parity_position.config(state='disabled')
    crc_type_label.config(state='disabled')
    crc_type.config(state='disabled')
    crc_start_value_label.config(state='disabled')
    crc_start_value.config(state='disabled')
    crc_polynomial_label.config(state='disabled')
    crc_polynomial.config(state='disabled')
    crc_start_index_label.config(state='disabled')
    crc_start_index.config(state='disabled')
    crc_end_index_label.config(state='disabled')
    crc_end_index.config(state='disabled')

    if selected_option == "Parity":
        parity_position.config(state='normal')
    elif selected_option == "CRC":
        crc_type_label.config(state='normal')
        crc_type.config(state='normal')
        crc_start_value_label.config(state='normal')
        crc_start_value.config(state='normal')
        crc_polynomial_label.config(state='normal')
        crc_polynomial.config(state='normal')
        crc_start_index_label.config(state='normal')
        crc_start_index.config(state='normal')
        crc_end_index_label.config(state='normal')
        crc_end_index.config(state='normal')

def generate_json():
    config_data = {
        "Frame Size": frame_size_var.get(),
        "MOSI Configuration": {
            "Address Start Index": entries['Address Start Index'].get(),
            "Address End Index": entries['Address End Index'].get(),
            "R/W Bit Position": entries['R/W Bit Position'].get(),
            "Data Start Index": entries['Data Start Index'].get(),
            "Data End Index": entries['Data End Index'].get(),
            "Integrity Check": integrity_var.get(),
            "Parity Position": parity_position.get() if integrity_var.get() == "Parity" else None,
            "CRC Details": {
                "CRC Type": crc_type.get(),
                "CRC Start Value": crc_start_value.get(),
                "CRC Polynomial": crc_polynomial.get(),
                "CRC Start Index": crc_start_index.get(),
                "CRC End Index": crc_end_index.get()
            } if integrity_var.get() == "CRC" else None
        }
    }
    with open('config.json', 'w') as json_file:
        json.dump(config_data, json_file, indent=4)
    print("JSON configuration file has been generated.")

root = tk.Tk()
root.title("SPI Configuration GUI")
root.geometry("500x800")  # Adjust size as needed

# General Settings Frame
general_frame = ttk.LabelFrame(root, text='SPI General Settings', padding=(20, 10))
general_frame.pack(fill='x', expand=True, padx=10, pady=10)

# Frame Size Selection
frame_size_var = tk.StringVar(value='8')
frame_size_label = ttk.Label(general_frame, text="Frame Size:")
frame_size_label.grid(row=0, column=0, padx=5, pady=5)
frame_size_dropdown = ttk.Combobox(general_frame, textvariable=frame_size_var, values=["8", "16", "32", "48", "64"], state="readonly")
frame_size_dropdown.grid(row=0, column=1, padx=5, pady=5)
frame_size_dropdown.bind("<<ComboboxSelected>>", update_frame_visual)

# MOSI Configuration Frame
mosi_frame = ttk.LabelFrame(root, text='MOSI Configuration', padding=(20, 10))
mosi_frame.pack(fill='x', expand=True, padx=10, pady=10)

fields = ["Address Start Index", "Address End Index", "R/W Bit Position", "Data Start Index", "Data End Index"]
entries = {}
row = 1
for field in fields:
    label = ttk.Label(mosi_frame, text=f"{field}:")
    label.grid(row=row, column=0, sticky='w', padx=5, pady=5)
    entry = ttk.Entry(mosi_frame, width=10)
    entry.grid(row=row, column=1, sticky='w', padx=5)
    entry.bind('<KeyRelease>', lambda e: update_frame_visual())
    entries[field] = entry
    row += 1

# Integrity Check
integrity_var = tk.StringVar()
integrity_option = ttk.Combobox(mosi_frame, textvariable=integrity_var, values=["None", "Parity", "CRC"], state="readonly")
integrity_option.grid(row=row, column=0, padx=5, pady=5)
integrity_option.bind("<<ComboboxSelected>>", enable_disable_fields)
row += 1

# Parity Position
parity_position = ttk.Entry(mosi_frame, width=10, state='disabled')
parity_position.grid(row=row, column=1, padx=5, pady=5)
row += 1

# CRC Options with Labels
crc_type_label = ttk.Label(mosi_frame, text="CRC Type:", state='disabled')
crc_type_label.grid(row=row, column=0, padx=5, pady=5)
crc_type = ttk.Combobox(mosi_frame, values=["Direct", "Indirect"], state='disabled')
crc_type.grid(row=row, column=1, padx=5, pady=5)
row += 1

crc_start_value_label = ttk.Label(mosi_frame, text="CRC Start Value:", state='disabled')
crc_start_value_label.grid(row=row, column=0, padx=5, pady=5)
crc_start_value = ttk.Entry(mosi_frame, width=10, state='disabled')
crc_start_value.grid(row=row, column=1, padx=5, pady=5)
row += 1

crc_polynomial_label = ttk.Label(mosi_frame, text="CRC Polynomial:", state='disabled')
crc_polynomial_label.grid(row=row, column=0, padx=5, pady=5)
crc_polynomial = ttk.Entry(mosi_frame, width=10, state='disabled')
crc_polynomial.grid(row=row, column=1, padx=5, pady=5)
row += 1

crc_start_index_label = ttk.Label(mosi_frame, text="CRC Start Index:", state='disabled')
crc_start_index_label.grid(row=row, column=0, padx=5, pady=5)
crc_start_index = ttk.Entry(mosi_frame, width=10, state='disabled')
crc_start_index.grid(row=row, column=1, padx=5, pady=5)
row += 1

crc_end_index_label = ttk.Label(mosi_frame, text="CRC End Index:", state='disabled')
crc_end_index_label.grid(row=row, column=0, padx=5, pady=5)
crc_end_index = ttk.Entry(mosi_frame, width=10, state='disabled')
crc_end_index.grid(row=row, column=1, padx=5, pady=5)
row += 1



# Canvas for Frame Visual Representation
canvas = tk.Canvas(root, width=440, height=100)
canvas.pack(padx=10, pady=20, fill='both', expand=True)


# Generate Button
generate_button = ttk.Button(root, text="Generate JSON", command=generate_json)
generate_button.pack(pady=10)
# Default Button
default_button = ttk.Button(root, text="Set Default Values", command=set_defaults)
default_button.pack(pady=10)


root.update_idletasks()  # Ensure GUI updates are processed
root.mainloop()

if __name__ == "__main__":
    main()
