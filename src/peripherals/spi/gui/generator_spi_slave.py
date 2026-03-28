import tkinter as tk
from tkinter import ttk, filedialog, messagebox
import json

class SPISlaveGenerator:
    def __init__(self, root):
        self.root = root
        self.root.title("SPI Slave Generator")

        self.notebook = ttk.Notebook(root)
        self.notebook.pack(pady=10, expand=True)

        self.create_mosi_frame_config()
        self.create_miso_frame_config()
        self.create_advanced_config()

    def create_mosi_frame_config(self):
        frame = ttk.Frame(self.notebook)
        self.notebook.add(frame, text="MOSI Frame Config")

        # Add GUI components for MOSI Frame Configuration
        ttk.Label(frame, text="SPI Clock Polarity and Phase").grid(column=0, row=0, padx=10, pady=10)
        self.cpol_cpha = ttk.Combobox(frame, values=["0", "1", "2", "3"])
        self.cpol_cpha.grid(column=1, row=0, padx=10, pady=10)
        self.cpol_cpha.current(0)

        self.daisy_chain_mode = tk.BooleanVar()
        ttk.Checkbutton(frame, text="Daisy Chain Mode", variable=self.daisy_chain_mode).grid(column=2, row=0, padx=10, pady=10)

        ttk.Label(frame, text="SPI Shift Width").grid(column=0, row=1, padx=10, pady=10)
        self.spi_shift_width = ttk.Combobox(frame, values=[8, 16, 32, 48, 64])
        self.spi_shift_width.grid(column=1, row=1, padx=10, pady=10)
        self.spi_shift_width.current(2)

        ttk.Label(frame, text="Address First Index").grid(column=0, row=2, padx=10, pady=10)
        self.address_first_index = tk.Entry(frame)
        self.address_first_index.grid(column=1, row=2, padx=10, pady=10)

        ttk.Label(frame, text="Address Last Index").grid(column=2, row=2, padx=10, pady=10)
        self.address_last_index = tk.Entry(frame)
        self.address_last_index.grid(column=3, row=2, padx=10, pady=10)

        ttk.Label(frame, text="Data First Index").grid(column=0, row=3, padx=10, pady=10)
        self.data_first_index = tk.Entry(frame)
        self.data_first_index.grid(column=1, row=3, padx=10, pady=10)

        ttk.Label(frame, text="Data Last Index").grid(column=2, row=3, padx=10, pady=10)
        self.data_last_index = tk.Entry(frame)
        self.data_last_index.grid(column=3, row=3, padx=10, pady=10)

        ttk.Label(frame, text="Read/Write Bit Position").grid(column=0, row=4, padx=10, pady=10)
        self.bit_position = tk.Entry(frame)
        self.bit_position.grid(column=1, row=4, padx=10, pady=10)

        self.use_crc = tk.BooleanVar()
        ttk.Checkbutton(frame, text="Use CRC", variable=self.use_crc, command=self.toggle_crc_options).grid(column=0, row=5, padx=10, pady=10)

        ttk.Label(frame, text="CRC Type").grid(column=0, row=6, padx=10, pady=10)
        self.crc_type = ttk.Combobox(frame, values=["Direct", "Indirect"])
        self.crc_type.grid(column=1, row=6, padx=10, pady=10)
        self.crc_type.config(state=tk.DISABLED)

        ttk.Label(frame, text="CRC Polynomial (binary)").grid(column=0, row=7, padx=10, pady=10)
        self.crc_poly = tk.Entry(frame)
        self.crc_poly.grid(column=1, row=7, padx=10, pady=10)
        self.crc_poly.config(state=tk.DISABLED)

        ttk.Label(frame, text="CRC Start Value").grid(column=0, row=8, padx=10, pady=10)
        self.crc_start = tk.Entry(frame)
        self.crc_start.grid(column=1, row=8, padx=10, pady=10)
        self.crc_start.config(state=tk.DISABLED)

        ttk.Label(frame, text="CRC First Index").grid(column=0, row=9, padx=10, pady=10)
        self.crc_first_index = tk.Entry(frame)
        self.crc_first_index.grid(column=1, row=9, padx=10, pady=10)
        self.crc_first_index.config(state=tk.DISABLED)

        ttk.Label(frame, text="CRC Last Index").grid(column=2, row=9, padx=10, pady=10)
        self.crc_last_index = tk.Entry(frame)
        self.crc_last_index.grid(column=3, row=9, padx=10, pady=10)
        self.crc_last_index.config(state=tk.DISABLED)

        self.use_parity = tk.BooleanVar()
        ttk.Checkbutton(frame, text="Use Parity", variable=self.use_parity, command=self.toggle_parity_options).grid(column=0, row=10, padx=10, pady=10)

        ttk.Label(frame, text="Parity Position").grid(column=0, row=11, padx=10, pady=10)
        self.parity_position = tk.Entry(frame)
        self.parity_position.grid(column=1, row=11, padx=10, pady=10)
        self.parity_position.config(state=tk.DISABLED)

        self.bit_order = tk.StringVar(value="MSB")
        ttk.Label(frame, text="Bit Order").grid(column=0, row=12, padx=10, pady=10)
        ttk.Radiobutton(frame, text="MSB First", variable=self.bit_order, value="MSB").grid(column=1, row=12, padx=10, pady=10, sticky='w')
        ttk.Radiobutton(frame, text="LSB First", variable=self.bit_order, value="LSB").grid(column=2, row=12, padx=10, pady=10, sticky='e')

        self.canvas = tk.Canvas(frame, height=200, width=800, bg='white')
        self.canvas.grid(column=0, row=13, columnspan=4, padx=10, pady=10)

        self.update_button = ttk.Button(frame, text="Update MOSI Frame", command=self.update_frame_visualization)
        self.update_button.grid(column=0, row=14, columnspan=4, padx=10, pady=10)

        self.default_button = ttk.Button(frame, text="Default Values", command=self.set_default_values)
        self.default_button.grid(column=0, row=15, columnspan=4, padx=10, pady=10)

    def create_miso_frame_config(self):
        frame = ttk.Frame(self.notebook)
        self.notebook.add(frame, text="MISO Frame Config")

        # Add GUI components for MISO Frame Configuration
        ttk.Label(frame, text="SPI Error Bit Position").grid(column=0, row=0, padx=10, pady=10)
        self.spi_error_position = tk.Entry(frame)
        self.spi_error_position.grid(column=1, row=0, padx=10, pady=10)

        ttk.Label(frame, text="Bus Error Bit Position").grid(column=2, row=0, padx=10, pady=10)
        self.bus_error_position = tk.Entry(frame)
        self.bus_error_position.grid(column=3, row=0, padx=10, pady=10)

        ttk.Label(frame, text="External Status First Index").grid(column=0, row=1, padx=10, pady=10)
        self.ext_status_first_index = tk.Entry(frame)
        self.ext_status_first_index.grid(column=1, row=1, padx=10, pady=10)

        ttk.Label(frame, text="External Status Last Index").grid(column=2, row=1, padx=10, pady=10)
        self.ext_status_last_index = tk.Entry(frame)
        self.ext_status_last_index.grid(column=3, row=1, padx=10, pady=10)

        ttk.Label(frame, text="Address Feedback First Index").grid(column=0, row=2, padx=10, pady=10)
        self.address_feedback_first_index = tk.Entry(frame)
        self.address_feedback_first_index.grid(column=1, row=2, padx=10, pady=10)

        ttk.Label(frame, text="Address Feedback Last Index").grid(column=2, row=2, padx=10, pady=10)
        self.address_feedback_last_index = tk.Entry(frame)
        self.address_feedback_last_index.grid(column=3, row=2, padx=10, pady=10)

        ttk.Label(frame, text="Data First Index").grid(column=0, row=3, padx=10, pady=10)
        self.miso_data_first_index = tk.Entry(frame)
        self.miso_data_first_index.grid(column=1, row=3, padx=10, pady=10)

        ttk.Label(frame, text="Data Last Index").grid(column=2, row=3, padx=10, pady=10)
        self.miso_data_last_index = tk.Entry(frame)
        self.miso_data_last_index.grid(column=3, row=3, padx=10, pady=10)

        self.miso_use_crc = tk.BooleanVar()
        ttk.Checkbutton(frame, text="Use CRC", variable=self.miso_use_crc, command=self.toggle_miso_crc_options).grid(column=0, row=4, padx=10, pady=10)

        ttk.Label(frame, text="CRC Type").grid(column=0, row=5, padx=10, pady=10)
        self.miso_crc_type = ttk.Combobox(frame, values=["Direct", "Indirect"])
        self.miso_crc_type.grid(column=1, row=5, padx=10, pady=10)
        self.miso_crc_type.config(state=tk.DISABLED)

        ttk.Label(frame, text="CRC Polynomial (binary)").grid(column=0, row=6, padx=10, pady=10)
        self.miso_crc_poly = tk.Entry(frame)
        self.miso_crc_poly.grid(column=1, row=6, padx=10, pady=10)
        self.miso_crc_poly.config(state=tk.DISABLED)

        ttk.Label(frame, text="CRC Start Value").grid(column=0, row=7, padx=10, pady=10)
        self.miso_crc_start = tk.Entry(frame)
        self.miso_crc_start.grid(column=1, row=7, padx=10, pady=10)
        self.miso_crc_start.config(state=tk.DISABLED)

        ttk.Label(frame, text="CRC First Index").grid(column=0, row=8, padx=10, pady=10)
        self.miso_crc_first_index = tk.Entry(frame)
        self.miso_crc_first_index.grid(column=1, row=8, padx=10, pady=10)
        self.miso_crc_first_index.config(state=tk.DISABLED)

        ttk.Label(frame, text="CRC Last Index").grid(column=2, row=8, padx=10, pady=10)
        self.miso_crc_last_index = tk.Entry(frame)
        self.miso_crc_last_index.grid(column=3, row=8, padx=10, pady=10)
        self.miso_crc_last_index.config(state=tk.DISABLED)

        self.miso_use_parity = tk.BooleanVar()
        ttk.Checkbutton(frame, text="Use Parity", variable=self.miso_use_parity, command=self.toggle_miso_parity_options).grid(column=0, row=9, padx=10, pady=10)

        ttk.Label(frame, text="Parity Position").grid(column=0, row=10, padx=10, pady=10)
        self.miso_parity_position = tk.Entry(frame)
        self.miso_parity_position.grid(column=1, row=10, padx=10, pady=10)
        self.miso_parity_position.config(state=tk.DISABLED)

        self.miso_bit_order = tk.StringVar(value="MSB")
        ttk.Label(frame, text="Bit Order").grid(column=0, row=11, padx=10, pady=10)
        ttk.Radiobutton(frame, text="MSB First", variable=self.miso_bit_order, value="MSB").grid(column=1, row=11, padx=10, pady=10, sticky='w')
        ttk.Radiobutton(frame, text="LSB First", variable=self.miso_bit_order, value="LSB").grid(column=2, row=11, padx=10, pady=10, sticky='e')

        self.miso_canvas = tk.Canvas(frame, height=200, width=800, bg='white')
        self.miso_canvas.grid(column=0, row=12, columnspan=4, padx=10, pady=10)

        self.update_miso_button = ttk.Button(frame, text="Update MISO Frame", command=self.update_miso_frame_visualization)
        self.update_miso_button.grid(column=0, row=13, columnspan=4, padx=10, pady=10)

        self.miso_default_button = ttk.Button(frame, text="Default Values", command=self.set_miso_default_values)
        self.miso_default_button.grid(column=0, row=14, columnspan=4, padx=10, pady=10)

    def create_advanced_config(self):
        frame = ttk.Frame(self.notebook)
        self.notebook.add(frame, text="Advanced Config")

        # Add GUI components for Advanced Configuration
        self.address_feedback = tk.BooleanVar()
        ttk.Checkbutton(frame, text="Address Feedback in MISO Frame", variable=self.address_feedback).grid(column=0, row=0, padx=10, pady=10)

        self.side_band_flags = tk.BooleanVar()
        ttk.Checkbutton(frame, text="Side Band Flags with Address Feedback in MISO Frame", variable=self.side_band_flags).grid(column=0, row=1, padx=10, pady=10)

        self.external_status_flags = tk.BooleanVar()
        ttk.Checkbutton(frame, text="External Status Flags Replace Special Status Flags in MISO Frame", variable=self.external_status_flags).grid(column=0, row=2, padx=10, pady=10)

        self.address_remapping = tk.BooleanVar()
        ttk.Checkbutton(frame, text="Address Remapping Required", variable=self.address_remapping).grid(column=0, row=3, padx=10, pady=10)

        self.generate_button = ttk.Button(frame, text="Generate SPI Slave Configuration", command=self.generate_spi_slave)
        self.generate_button.grid(column=0, row=4, columnspan=2, padx=10, pady=10)

    def toggle_crc_options(self):
        state = tk.NORMAL if self.use_crc.get() else tk.DISABLED
        self.crc_type.config(state = state)
        self.crc_poly.config(state = state)
        self.crc_start.config(state = state)
        self.crc_first_index.config(state = state)
        self.crc_last_index.config(state = state)

    def toggle_parity_options(self):
        state = tk.NORMAL if self.use_parity.get() else tk.DISABLED
        self.parity_position.config(state = state)

    def toggle_miso_crc_options(self):
        state = tk.NORMAL if self.miso_use_crc.get() else tk.DISABLED
        self.miso_crc_type.config(state = state)
        self.miso_crc_poly.config(state = state)
        self.miso_crc_start.config(state = state)
        self.miso_crc_first_index.config(state = state)
        self.miso_crc_last_index.config(state = state)

    def toggle_miso_parity_options(self):
        state = tk.NORMAL if self.miso_use_parity.get() else tk.DISABLED
        self.miso_parity_position.config(state = state)

    def set_default_values(self):
        self.cpol_cpha.set("0")
        self.daisy_chain_mode.set(False)
        self.spi_shift_width.set(32)
        self.address_first_index.delete(0, tk.END)
        self.address_last_index.delete(0, tk.END)
        self.data_first_index.delete(0, tk.END)
        self.data_last_index.delete(0, tk.END)
        self.bit_position.delete(0, tk.END)
        self.use_crc.set(False)
        self.crc_type.set("")
        self.crc_poly.delete(0, tk.END)
        self.crc_start.delete(0, tk.END)
        self.crc_first_index.delete(0, tk.END)
        self.crc_last_index.delete(0, tk.END)
        self.use_parity.set(False)
        self.parity_position.delete(0, tk.END)
        self.bit_order.set("MSB")
        self.update_frame_visualization()

    def set_miso_default_values(self):
        self.spi_error_position.delete(0, tk.END)
        self.bus_error_position.delete(0, tk.END)
        self.ext_status_first_index.delete(0, tk.END)
        self.ext_status_last_index.delete(0, tk.END)
        self.address_feedback_first_index.delete(0, tk.END)
        self.address_feedback_last_index.delete(0, tk.END)
        self.miso_data_first_index.delete(0, tk.END)
        self.miso_data_last_index.delete(0, tk.END)
        self.miso_use_crc.set(False)
        self.miso_crc_type.set("")
        self.miso_crc_poly.delete(0, tk.END)
        self.miso_crc_start.delete(0, tk.END)
        self.miso_crc_first_index.delete(0, tk.END)
        self.miso_crc_last_index.delete(0, tk.END)
        self.miso_use_parity.set(False)
        self.miso_parity_position.delete(0, tk.END)
        self.miso_bit_order.set("MSB")
        self.update_miso_frame_visualization()

    def update_frame_visualization(self):
        # Clear the previous frame
        self.canvas.delete("all")

        try:
            address_first_index = int(self.address_first_index.get())
            address_last_index = int(self.address_last_index.get())
            data_first_index = int(self.data_first_index.get())
            data_last_index = int(self.data_last_index.get())
            bit_position = int(self.bit_position.get())
            if self.use_crc.get():
                crc_first_index = int(self.crc_first_index.get())
                crc_last_index = int(self.crc_last_index.get())
            else:
                crc_first_index = crc_last_index = None
            if self.use_parity.get():
                parity_position = int(self.parity_position.get())
            else:
                parity_position = None
        except ValueError:
            messagebox.showerror("Invalid Input", "Please enter valid index values.")
            return

        # Draw the frame based on bit order
        if self.bit_order.get() == "MSB":
            indices = list(range(int(self.spi_shift_width.get()) - 1, -1, -1))
        else:
            indices = list(range(int(self.spi_shift_width.get())))

        box_width = 20
        box_height = 40

        for i, bit_index in enumerate(indices):
            x1, y1 = i * box_width, 0
            x2, y2 = x1 + box_width, y1 + box_height

            # Set the color based on the type of bit
            if address_first_index <= bit_index <= address_last_index:
                color = "lightblue"
                text = f"A{address_last_index - bit_index}"
            elif data_first_index <= bit_index <= data_last_index:
                color = "lightgreen"
                text = f"D{data_last_index - bit_index}"
            elif bit_index == bit_position:
                color = "lightcoral"
                text = "RW"
            elif crc_first_index is not None and crc_first_index <= bit_index <= crc_last_index:
                color = "lightyellow"
                text = f"C{crc_last_index - bit_index}"
            elif parity_position is not None and bit_index == parity_position:
                color = "lightpink"
                text = "P"
            else:
                color = "white"
                text = ""

            self.canvas.create_rectangle(x1, y1, x2, y2, fill=color)
            self.canvas.create_text((x1 + x2) / 2, (y1 + y2) / 2, text=text, font=("Helvetica", 10))

        # Add the bit index on top
        for i, bit_index in enumerate(indices):
            x1, y1 = i * box_width, -20
            self.canvas.create_text((x1 + x1 + box_width) / 2, y1, text=str(bit_index), font=("Helvetica", 10))

    def update_miso_frame_visualization(self):
        # Clear the previous frame
        self.miso_canvas.delete("all")

        try:
            spi_error_position = int(self.spi_error_position.get())
            bus_error_position = int(self.bus_error_position.get())
            ext_status_first_index = int(self.ext_status_first_index.get())
            ext_status_last_index = int(self.ext_status_last_index.get())
            address_feedback_first_index = int(self.address_feedback_first_index.get())
            address_feedback_last_index = int(self.address_feedback_last_index.get())
            miso_data_first_index = int(self.miso_data_first_index.get())
            miso_data_last_index = int(self.miso_data_last_index.get())
            if self.miso_use_crc.get():
                miso_crc_first_index = int(self.miso_crc_first_index.get())
                miso_crc_last_index = int(self.miso_crc_last_index.get())
            else:
                miso_crc_first_index = miso_crc_last_index = None
            if self.miso_use_parity.get():
                miso_parity_position = int(self.miso_parity_position.get())
            else:
                miso_parity_position = None
        except ValueError:
            messagebox.showerror("Invalid Input", "Please enter valid index values.")
            return

        # Draw the frame based on bit order
        if self.miso_bit_order.get() == "MSB":
            indices = list(range(int(self.spi_shift_width.get()) - 1, -1, -1))
        else:
            indices = list(range(int(self.spi_shift_width.get())))

        box_width = 25
        box_height = 50

        for i, bit_index in enumerate(indices):
            x1, y1 = i * box_width, 0
            x2, y2 = x1 + box_width, y1 + box_height

            # Set the color based on the type of bit
            if ext_status_first_index <= bit_index <= ext_status_last_index:
                color = "lightblue"
                text = f"E{ext_status_last_index - bit_index}"
            elif address_feedback_first_index <= bit_index <= address_feedback_last_index:
                color = "lightgreen"
                text = f"A{address_feedback_last_index - bit_index}"
            elif miso_data_first_index <= bit_index <= miso_data_last_index:
                color = "lightyellow"
                text = f"D{miso_data_last_index - bit_index}"
            elif bit_index == spi_error_position:
                color = "lightcoral"
                text = "SE"
            elif bit_index == bus_error_position:
                color = "lightpink"
                text = "BE"
            elif miso_crc_first_index is not None and miso_crc_first_index <= bit_index <= miso_crc_last_index:
                color = "lightyellow"
                text = f"C{miso_crc_last_index - bit_index}"
            elif miso_parity_position is not None and bit_index == miso_parity_position:
                color = "lightpink"
                text = "P"
            else:
                color = "white"
                text = ""

            self.miso_canvas.create_rectangle(x1, y1, x2, y2, fill=color)
            self.miso_canvas.create_text((x1 + x2) / 2, (y1 + y2) / 2, text=text, font=("Helvetica", 10))

        # Add the bit index on top
        for i, bit_index in enumerate(indices):
            x1, y1 = i * box_width, -20
            self.miso_canvas.create_text((x1 + x1 + box_width) / 2, y1, text=str(bit_index), font=("Helvetica", 10))

    def generate_spi_slave(self):
        config = {
            "CPOL_CPHA": self.cpol_cpha.get(),
            "DaisyChainMode": self.daisy_chain_mode.get(),
            "SPIShiftWidth": int(self.spi_shift_width.get()),
            "AddressFirstIndex": int(self.address_first_index.get()),
            "AddressLastIndex": int(self.address_last_index.get()),
            "DataFirstIndex": int(self.data_first_index.get()),
            "DataLastIndex": int(self.data_last_index.get()),
            "BitPosition": int(self.bit_position.get()),
            "UseCRC": self.use_crc.get(),
            "CRCType": self.crc_type.get() if self.use_crc.get() else None,
            "CRCPolynomial": self.crc_poly.get() if self.use_crc.get() else None,
            "CRCStartValue": self.crc_start.get() if self.use_crc.get() else None,
            "CRCFirstIndex": int(self.crc_first_index.get()) if self.use_crc.get() else None,
            "CRCLastIndex": int(self.crc_last_index.get()) if self.use_crc.get() else None,
            "UseParity": self.use_parity.get(),
            "ParityPosition": int(self.parity_position.get()) if self.use_parity.get() else None,
            "BitOrder": self.bit_order.get(),
            "SPIErrorPosition": int(self.spi_error_position.get()),
            "BusErrorPosition": int(self.bus_error_position.get()),
            "ExtStatusFirstIndex": int(self.ext_status_first_index.get()),
            "ExtStatusLastIndex": int(self.ext_status_last_index.get()),
            "AddressFeedbackFirstIndex": int(self.address_feedback_first_index.get()),
            "AddressFeedbackLastIndex": int(self.address_feedback_last_index.get()),
            "MISODataFirstIndex": int(self.miso_data_first_index.get()),
            "MISODataLastIndex": int(self.miso_data_last_index.get()),
            "MISOUseCRC": self.miso_use_crc.get(),
            "MISOCRCType": self.miso_crc_type.get() if self.miso_use_crc.get() else None,
            "MISOCRCPolynomial": self.miso_crc_poly.get() if self.miso_use_crc.get() else None,
            "MISOCRCStartValue": self.miso_crc_start.get() if self.miso_use_crc.get() else None,
            "MISOCRCFirstIndex": int(self.miso_crc_first_index.get()) if self.miso_use_crc.get() else None,
            "MISOCRCLastIndex": int(self.miso_crc_last_index.get()) if self.miso_use_crc.get() else None,
            "MISOUseParity": self.miso_use_parity.get(),
            "MISOParityPosition": int(self.miso_parity_position.get()) if self.miso_use_parity.get() else None,
            "MISOBitOrder": self.miso_bit_order.get(),
            "AddressFeedback": self.address_feedback.get(),
            "SideBandFlags": self.side_band_flags.get(),
            "ExternalStatusFlags": self.external_status_flags.get(),
            "AddressRemapping": self.address_remapping.get(),
        }

        file_path = filedialog.asksaveasfilename(defaultextension=".json", filetypes=[("JSON files", "*.json")])
        if file_path:
            with open(file_path, 'w') as f:
                json.dump(config, f, indent=4)
            messagebox.showinfo("Success", "SPI Slave configuration generated successfully.")

if __name__ == "__main__":
    root = tk.Tk()
    app = SPISlaveGenerator(root)
    root.mainloop()
