# UART Serial Monitor

## Setup

### 1. Install `screen`
```bash
sudo apt install screen
```

### 2. Find Your Port
Plug in your board and check its name:
```bash
ls -l /dev/serial/by-id/
```

### 3. Connect
Replace `/dev/ttyUSB0` with your port and `115200` with your baud rate:
```bash
screen /dev/ttyUSB0 115200
```

*(If you get "Permission denied", run `sudo usermod -aG dialout $USER` and reboot).*

### 4. Exit
Press **`Ctrl + A`**, then **`K`**, then **`Y`**.

---

## Usage

### 1. Initialize UART
Pass the **same baud rate** you used in `screen` (e.g., `115200`) to `uart_init`:
```c
uart_init(115200);
```

### 2. Print to Serial Monitor
Use standard `printf` to send text over UART, and end lines with `\r\n` (carriage return + newline) so `screen` resets the cursor to the start of the next line:
```c
printf("Hello, UART!\r\n");
```
