
#include <stdint.h>
#include <stddef.h>

#define VGA_WIDTH   80
#define VGA_HEIGHT  25
#define VGA_MEMORY  ((volatile uint16_t*)0xB8000)

#define MULTIBOOT_BOOTLOADER_MAGIC 0x2BADB002

#define KERNEL_NAME     "OX-Kernel"
#define KERNEL_VERSION  "1.0"

typedef enum {
    BLACK = 0,
    BLUE,
    GREEN,
    CYAN,
    RED,
    MAGENTA,
    BROWN,
    LIGHT_GREY,
    DARK_GREY,
    LIGHT_BLUE,
    LIGHT_GREEN,
    LIGHT_CYAN,
    LIGHT_RED,
    LIGHT_MAGENTA,
    YELLOW,
    WHITE
} vga_color_t;

typedef enum {
    LOG_INFO,
    LOG_WARN,
    LOG_ERROR
} log_level_t;

static size_t cursor_row = 0;
static size_t cursor_column = 0;

static uint8_t current_color;

static volatile uint16_t* const vga_buffer = VGA_MEMORY;

/* Console */

static uint8_t vga_color(vga_color_t fg, vga_color_t bg)
{
    return (uint8_t)(fg | (bg << 4));
}

static uint16_t vga_entry(char c, uint8_t color)
{
    return (uint16_t)(uint8_t)c | ((uint16_t)color << 8);
}

static void console_set_color(vga_color_t fg, vga_color_t bg)
{
    current_color = vga_color(fg, bg);
}

static void console_clear(void)
{
    for (size_t i = 0; i < VGA_WIDTH * VGA_HEIGHT; i++) {
        vga_buffer[i] = vga_entry(' ', current_color);
    }

    cursor_row = 0;
    cursor_column = 0;
}

static void console_scroll(void)
{
    for (size_t y = 1; y < VGA_HEIGHT; y++) {
        for (size_t x = 0; x < VGA_WIDTH; x++) {
            vga_buffer[(y - 1) * VGA_WIDTH + x] =
                vga_buffer[y * VGA_WIDTH + x];
        }
    }

    for (size_t x = 0; x < VGA_WIDTH; x++) {
        vga_buffer[(VGA_HEIGHT - 1) * VGA_WIDTH + x] =
            vga_entry(' ', current_color);
    }

    cursor_row = VGA_HEIGHT - 1;
}

static void console_newline(void)
{
    cursor_column = 0;
    cursor_row++;

    if (cursor_row >= VGA_HEIGHT) {
        console_scroll();
    }
}

static void console_putchar(char c)
{
    if (c == '\n') {
        console_newline();
        return;
    }

    if (c == '\r') {
        cursor_column = 0;
        return;
    }

    if (c == '\t') {
        size_t spaces = 4 - (cursor_column % 4);

        while (spaces--) {
            console_putchar(' ');
        }

        return;
    }

    vga_buffer[cursor_row * VGA_WIDTH + cursor_column] =
        vga_entry(c, current_color);

    cursor_column++;

    if (cursor_column >= VGA_WIDTH) {
        console_newline();
    }
}

static void console_write(const char* str)
{
    while (*str) {
        console_putchar(*str++);
    }
}

/* Logging */

static const char* log_level_name(log_level_t level)
{
    switch (level) {
        case LOG_INFO:
            return "info";

        case LOG_WARN:
            return "warn";

        case LOG_ERROR:
            return "error";

        default:
            return "unknown";
    }
}

static void kernel_log(
    log_level_t level,
    const char* component,
    const char* message
)
{
    vga_color_t level_color;

    switch (level) {
        case LOG_INFO:
            level_color = LIGHT_GREEN;
            break;

        case LOG_WARN:
            level_color = YELLOW;
            break;

        case LOG_ERROR:
            level_color = LIGHT_RED;
            break;

        default:
            level_color = LIGHT_GREY;
            break;
    }

    console_set_color(DARK_GREY, BLACK);
    console_putchar('[');

    console_set_color(LIGHT_CYAN, BLACK);
    console_write(component);

    console_set_color(DARK_GREY, BLACK);
    console_write("] [");

    console_set_color(level_color, BLACK);
    console_write(log_level_name(level));

    console_set_color(DARK_GREY, BLACK);
    console_write("] ");

    console_set_color(LIGHT_GREY, BLACK);
    console_write(message);

    console_putchar('\n');
}

/* Panic */

__attribute__((noreturn))
static void kernel_panic(const char* reason)
{
    __asm__ volatile ("cli");

    console_set_color(LIGHT_GREY, BLACK);
    console_clear();

    console_set_color(WHITE, RED);
    console_write(" kernel panic ");

    console_set_color(LIGHT_RED, BLACK);
    console_write("\n\n");
    console_write(reason);

    console_set_color(DARK_GREY, BLACK);
    console_write("\n\nsystem halted.\n");

    for (;;) {
        __asm__ volatile ("hlt");
    }
}

/* Kernel entry */

void kernel_main(uint32_t magic, uint32_t multiboot_info)
{
    (void)multiboot_info;

    console_set_color(LIGHT_GREY, BLACK);
    console_clear();

    if (magic != MULTIBOOT_BOOTLOADER_MAGIC) {
        kernel_panic("invalid multiboot magic");
    }

    console_set_color(LIGHT_CYAN, BLACK);
    console_write(KERNEL_NAME " " KERNEL_VERSION);

    console_set_color(DARK_GREY, BLACK);
    console_write(" - x86\n\n");

    kernel_log(LOG_INFO, "boot", "multiboot entry received");
    kernel_log(LOG_INFO, "console", "legacy VGA text buffer selected");
    kernel_log(LOG_INFO, "boot", "bootstrap stack is active");
    kernel_log(LOG_INFO, "kernel", "early initialization complete");

    console_putchar('\n');

    kernel_log(LOG_INFO, "kernel", "entering idle state");

    for (;;) {
        __asm__ volatile ("hlt");
    }
}
