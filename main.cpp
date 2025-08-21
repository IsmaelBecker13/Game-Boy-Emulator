#include <algorithm>
#include <array>
#include <bitset>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <ctime>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <getopt.h>
#include <iomanip>
#include <iostream>
#include <set>
#include <sstream>
#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <thread>
#include <unistd.h>
#include <vector>

#include <SDL3/SDL.h>
#include <SDL_ttf.h>


//mbc.h

class MBC {
   public:
    uint8_t *rom;
    uint8_t *ram;
    int rom_banks_count = 1;
    int ram_banks_count = 1;

    MBC(uint8_t *rom);
    MBC(uint8_t *rom, uint8_t *ram, int rom_banks_count, int ram_banks_count);
    virtual uint8_t read_byte(uint16_t address) = 0;
    virtual void write_byte(uint16_t address, uint8_t value) = 0;
};

class MBC0 : public MBC {
   public:
    using MBC::MBC;
    uint8_t read_byte(uint16_t address);
    void write_byte(uint16_t address, uint8_t value){};
};

class MBC1 : public MBC {
   public:
    bool ram_enabled = false;
    bool mode = false;
    uint8_t rom_bank = 1;
    uint8_t ram_bank = 0;

    using MBC::MBC;
    uint8_t read_byte(uint16_t address);
    void write_byte(uint16_t address, uint8_t value);
};

class MBC2 : public MBC1 {
   public:
    using MBC1::MBC1;
    uint8_t read_byte(uint16_t address);
    void write_byte(uint16_t address, uint8_t value);
};

class MBC3 : public MBC1 {
   public:
    using MBC1::MBC1;
    uint8_t read_byte(uint16_t address);
    void write_byte(uint16_t address, uint8_t value);
};

class MBC5 : public MBC1 {
   public:
    using MBC1::MBC1;
    uint8_t read_byte(uint16_t address);
    void write_byte(uint16_t address, uint8_t value);
};











//cartridge.h
class Cartridge {
   public:
    std::string rom_title;
    bool cgb_game = false;
    uint8_t mbc_type = 0x0;

    MBC *mbc;

    uint8_t *memory;
    uint8_t *ram;

    int rom_banks_count;
    int ram_banks_count;

    Cartridge(std::string rom, std::string save_file = "");

    void load_game_rom(std::string location);
    void detect_mbc_type(uint8_t type);
    int get_ram_banks_count(uint8_t type);

    uint8_t mbc_read(uint16_t address) { return mbc->read_byte(address); };
    void mbc_write(uint16_t address, uint8_t value) { mbc->write_byte(address, value); };

    void load_save_state(std::string save_file);
    void write_save_state();

    void printInfo();
};







//mmu.h
struct Colour {
    union {
        struct {
            uint8_t r, g, b, a;
        };
        uint8_t colours[4];
    };
};

class MMU {
   private:
    uint8_t noobboy_boot_rom[0x100] = {
        0x31, 0xfe, 0xff, 0xaf, 0x21, 0xff, 0x9f, 0x32, 0xcb, 0x7c, 0x20, 0xfb, 0x21, 0x26, 0xff, 0x0e, 0x11, 0x3e,
        0x80, 0x32, 0xe2, 0x0c, 0x3e, 0xf3, 0xe2, 0x32, 0x3e, 0x77, 0x77, 0x3e, 0xfc, 0xe0, 0x47, 0x11, 0xa8, 0x00,
        0x21, 0x10, 0x80, 0x1a, 0xcd, 0x95, 0x00, 0xcd, 0x96, 0x00, 0x13, 0x7b, 0xfe, 0x34, 0x20, 0xf3, 0x11, 0xd8,
        0x00, 0x06, 0x08, 0x1a, 0x13, 0x22, 0x23, 0x05, 0x20, 0xf9, 0x3e, 0x19, 0xea, 0x10, 0x99, 0x21, 0x2f, 0x99,
        0x0e, 0x0c, 0x3d, 0x28, 0x08, 0x32, 0x0d, 0x20, 0xf9, 0x2e, 0x0f, 0x18, 0xf3, 0x67, 0x3e, 0x64, 0x57, 0xe0,
        0x42, 0x3e, 0x91, 0xe0, 0x40, 0x04, 0x1e, 0x02, 0x0e, 0x0c, 0xf0, 0x44, 0xfe, 0x90, 0x20, 0xfa, 0x0d, 0x20,
        0xf7, 0x1d, 0x20, 0xf2, 0x0e, 0x13, 0x24, 0x7c, 0x1e, 0x83, 0xfe, 0x62, 0x28, 0x06, 0x1e, 0xc1, 0xfe, 0x64,
        0x20, 0x06, 0x7b, 0xe2, 0x0c, 0x3e, 0x87, 0xe2, 0xf0, 0x42, 0x90, 0xe0, 0x42, 0x15, 0x20, 0xd2, 0x05, 0x20,
        0x4f, 0x16, 0x20, 0x18, 0xcb, 0x4f, 0x06, 0x04, 0xc5, 0xcb, 0x11, 0x17, 0xc1, 0xcb, 0x11, 0x17, 0x05, 0x20,
        0xf5, 0x22, 0x23, 0x22, 0x23, 0xc9, 0xce, 0xed, 0x66, 0x66, 0x00, 0x07, 0x00, 0x08, 0x00, 0x0f, 0x33, 0x33,
        0x00, 0x0e, 0x76, 0x67, 0xc6, 0x6c, 0x00, 0x07, 0x00, 0x09, 0x00, 0x0b, 0xdc, 0xcc, 0x6e, 0xe6, 0xcc, 0xc7,
        0xdd, 0xd8, 0x99, 0x9f, 0xbb, 0xb3, 0x33, 0x3e, 0x66, 0x67, 0x66, 0x6c, 0xcc, 0xc7, 0xdc, 0xc8, 0xbf, 0x6c,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x21, 0xa8, 0x00, 0x11, 0xa8, 0x00, 0x1a, 0x13, 0xbe, 0x20,
        0xfe, 0x23, 0x7d, 0xfe, 0x34, 0x00, 0x00, 0x06, 0x19, 0x78, 0x86, 0x23, 0x05, 0x20, 0xfb, 0x86, 0x00, 0x00,
        0x3e, 0x01, 0xe0, 0x50};

   public:
    uint8_t memory[0xFFFF];
    Cartridge *cartridge;

    uint8_t joypad = 0xFF;

    bool cgb_mode = false;

    struct clock {
        int t = 0;
        int t_instr = 0;
    } clock;

    struct timer {
        uint16_t div = 0;
        uint8_t tima = 0;
        uint8_t tma = 0;
        uint8_t tac = 0;
    } timer;

    struct Sprite {
        bool ready;
        int y;
        int x;
        uint8_t tile;
        Colour *colourPalette;
        struct {
            union {
                struct {
                    uint8_t gbcPaletteNumber1 : 1;
                    uint8_t gbcPaletteNumber2 : 1;
                    uint8_t gbcPaletteNumber3 : 1;
                    uint8_t gbcVRAMBank : 1;
                    uint8_t paletteNumber : 1;
                    uint8_t xFlip : 1;
                    uint8_t yFlip : 1;
                    uint8_t renderPriority : 1;
                };
                uint8_t value;
            };
        } options;
    } sprites[40] = {Sprite()};

    struct Tile {
        uint8_t pixels[8][8] = {0};
    } tiles[384];

    const Colour palette_colours[4] = {
        {255, 255, 255, 255},
        {192, 192, 192, 255},
        {96, 96, 96, 255},
        {0, 0, 0, 255},
    };

    Colour palette_BGP[4] = {
        {255, 255, 255, 255},
        {0, 0, 0, 255},
        {0, 0, 0, 255},
        {0, 0, 0, 255},
    };

    Colour palette_OBP0[4] = {
        {0, 0, 0, 255},
        {0, 0, 0, 255},
        {0, 0, 0, 255},
        {0, 0, 0, 255},
    };

    Colour palette_OBP1[4] = {
        {0, 0, 0, 255},
        {0, 0, 0, 255},
        {0, 0, 0, 255},
        {0, 0, 0, 255},
    };

    bool romDisabled = false;
    bool is_halted = false;
    bool trigger_halt_bug = false;

    MMU(Cartridge *cartridge);

    void load_boot_rom(std::string location);
    void load_default_boot_rom();

    void write_byte(uint16_t address, uint8_t value);
    uint8_t read_byte(uint16_t address);

    void write_short(uint16_t address, uint16_t value);
    uint16_t read_short(uint16_t address);

    void write_short_stack(uint16_t *sp, uint16_t value);
    uint16_t read_short_stack(uint16_t *sp);

    void UpdateTile(uint16_t address, uint8_t value);
    void UpdateSprite(uint16_t address, uint8_t value);
    void UpdatePalette(Colour *palette, uint8_t value);

    void save_game_state();
};










//status.h
enum ColorModes { NORMAL = 0, RETRO = 1, GRAY = 2 };

struct Status {
    bool debug = false;

    bool isRunning = false;
    bool isPaused = false;
    bool doStep = false;
    bool soundEnabled = true;

    int colorMode = NORMAL;
};













//registers.h
enum RegisterFlags {
    FLAG_ZERO = (1 << 7),
    FLAG_SUBTRACT = (1 << 6),
    FLAG_HALF_CARRY = (1 << 5),
    FLAG_CARRY = (1 << 4)
};

class Registers {
   public:
    uint16_t pc = 0;  // Program Counter/Pointer
    uint16_t sp;      // Stack pointer

    struct {
        union {
            struct {
                uint8_t f;
                uint8_t a;
            };
            uint16_t af;
        };
    };

    struct {
        union {
            struct {
                uint8_t c;
                uint8_t b;
            };
            uint16_t bc;
        };
    };

    struct {
        union {
            struct {
                uint8_t e;
                uint8_t d;
            };
            uint16_t de;
        };
    };

    struct {
        union {
            struct {
                uint8_t l;
                uint8_t h;
            };
            uint16_t hl;
        };
    };

    void set_flags(uint8_t flags, bool state);
    bool is_flag_set(uint8_t flag);

    // Debug
    void print_flags();
    void print_registers();
};






//interrupts.h
enum InterruptFlags {
    INTERRUPT_VBLANK = (1 << 0),
    INTERRUPT_LCD = (1 << 1),
    INTERRUPT_TIMER = (1 << 2),
    INTERRUPT_SERIAL = (1 << 3),
    INTERRUPT_JOYPAD = (1 << 4)
};

class Interrupts {
    Registers* registers;
    MMU* mmu;

   public:
    bool IME;

    Interrupts(Registers* registers, MMU* mmu);

    bool check();
    void set_master_flag(bool state);
    bool is_master_enabled();
    void set_interrupt_flag(uint8_t flag);
    void unset_interrupt_flag(uint8_t flag);
    bool is_interrupt_enabled(uint8_t flag);
    bool is_interrupt_flag_set(uint8_t flag);
    void trigger_interrupt(InterruptFlags interrupt, uint8_t jump_pc);
};
















//instructions.h
class InstructionSet 
{
   private:
    Registers *registers;
    MMU *mmu;
    Interrupts *interrupts;

    void write_short_stack(uint16_t value);
    uint16_t read_short_stack();

    const uint8_t instructionTicks[256] = {
        4,  12, 8, 8,  4,  4,  8,  4,  20, 8,  8,  8, 4, 4,  8, 4,   // 0x0_
        4,  12, 8, 8,  4,  4,  8,  4,  12, 8,  8,  8, 4, 4,  8, 4,   // 0x1_
        0,  12, 8, 8,  4,  4,  8,  4,  0,  8,  8,  8, 4, 4,  8, 4,   // 0x2_
        0,  12, 8, 8,  12, 12, 12, 4,  0,  8,  8,  8, 4, 4,  8, 4,   // 0x3_
        4,  4,  4, 4,  4,  4,  8,  4,  4,  4,  4,  4, 4, 4,  8, 4,   // 0x4_
        4,  4,  4, 4,  4,  4,  8,  4,  4,  4,  4,  4, 4, 4,  8, 4,   // 0x5_
        4,  4,  4, 4,  4,  4,  8,  4,  4,  4,  4,  4, 4, 4,  8, 4,   // 0x6_
        8,  8,  8, 8,  8,  8,  4,  8,  4,  4,  4,  4, 4, 4,  8, 4,   // 0x7_
        4,  4,  4, 4,  4,  4,  8,  4,  4,  4,  4,  4, 4, 4,  8, 4,   // 0x8_
        4,  4,  4, 4,  4,  4,  8,  4,  4,  4,  4,  4, 4, 4,  8, 4,   // 0x9_
        4,  4,  4, 4,  4,  4,  8,  4,  4,  4,  4,  4, 4, 4,  8, 4,   // 0xa_
        4,  4,  4, 4,  4,  4,  8,  4,  4,  4,  4,  4, 4, 4,  8, 4,   // 0xb_
        0,  12, 0, 16, 0,  16, 8,  16, 0,  16, 0,  0, 0, 24, 8, 16,  // 0xc_
        0,  12, 0, 0,  0,  16, 8,  16, 0,  16, 0,  0, 0, 0,  8, 16,  // 0xd_
        12, 12, 8, 0,  0,  16, 8,  16, 16, 4,  16, 0, 0, 0,  8, 16,  // 0xe_
        12, 12, 8, 4,  0,  16, 8,  16, 12, 8,  16, 4, 0, 0,  8, 16   // 0xf_
    };
    const uint8_t extendedInstructionTicks[256] = {
        8, 8, 8, 8, 8, 8, 16, 8, 8, 8, 8, 8, 8, 8, 16, 8,  // 0x0_
        8, 8, 8, 8, 8, 8, 16, 8, 8, 8, 8, 8, 8, 8, 16, 8,  // 0x1_
        8, 8, 8, 8, 8, 8, 16, 8, 8, 8, 8, 8, 8, 8, 16, 8,  // 0x2_
        8, 8, 8, 8, 8, 8, 16, 8, 8, 8, 8, 8, 8, 8, 16, 8,  // 0x3_
        8, 8, 8, 8, 8, 8, 12, 8, 8, 8, 8, 8, 8, 8, 12, 8,  // 0x4_
        8, 8, 8, 8, 8, 8, 12, 8, 8, 8, 8, 8, 8, 8, 12, 8,  // 0x5_
        8, 8, 8, 8, 8, 8, 12, 8, 8, 8, 8, 8, 8, 8, 12, 8,  // 0x6_
        8, 8, 8, 8, 8, 8, 12, 8, 8, 8, 8, 8, 8, 8, 12, 8,  // 0x7_
        8, 8, 8, 8, 8, 8, 16, 8, 8, 8, 8, 8, 8, 8, 16, 8,  // 0x8_
        8, 8, 8, 8, 8, 8, 16, 8, 8, 8, 8, 8, 8, 8, 16, 8,  // 0x9_
        8, 8, 8, 8, 8, 8, 16, 8, 8, 8, 8, 8, 8, 8, 16, 8,  // 0xa_
        8, 8, 8, 8, 8, 8, 16, 8, 8, 8, 8, 8, 8, 8, 16, 8,  // 0xb_
        8, 8, 8, 8, 8, 8, 16, 8, 8, 8, 8, 8, 8, 8, 16, 8,  // 0xc_
        8, 8, 8, 8, 8, 8, 16, 8, 8, 8, 8, 8, 8, 8, 16, 8,  // 0xd_
        8, 8, 8, 8, 8, 8, 16, 8, 8, 8, 8, 8, 8, 8, 16, 8,  // 0xe_
        8, 8, 8, 8, 8, 8, 16, 8, 8, 8, 8, 8, 8, 8, 16, 8   // 0xf_
    };

   public:
    InstructionSet(Registers *registers, Interrupts *interrupts, MMU *memory);
    void execute(uint8_t opcode);

    void ret(bool condition);
    void xor_(uint8_t value);
    void inc(uint8_t *value);
    void dec(uint8_t *value);
    void add(uint8_t *destination, uint8_t value);
    void add(uint16_t *destination, uint16_t value);
    void add(uint16_t *destination, int8_t value);
    void ldhl(int8_t value);
    void adc(uint8_t value);
    void sbc(uint8_t value);
    void sub(uint8_t value);
    void and_(uint8_t value);
    void or_(uint8_t value);
    void cp(uint8_t value);
    void call(bool condition);
    void jump(bool condition);
    void jump_add(bool condition);
    void cp_n(uint8_t value);

    // Extended instructions
    void extended_execute(uint8_t opcode);
    void bit(uint8_t bit, uint8_t value);
    void res(uint8_t bit, uint8_t *rgst);
    void set(uint8_t bit, uint8_t *rgst);
    void rl(uint8_t *value);
    void rlc(uint8_t *value);
    void rr(uint8_t *value);
    void rrc(uint8_t *value);
    void rra();
    void rla();
    void rlca();
    void sla(uint8_t *value);
    void sra(uint8_t *value);
    void srl(uint8_t *value);
    void swap(uint8_t *value);
};



//cpu.h 
class CPU {
    InstructionSet *instructions;
    MMU *memory;
    Interrupts *interrupts;
    Registers *registers;

   public:
    CPU(Registers *registers, Interrupts *interrupts, MMU *memory);

    void reset();
    void step();
    void no_bootrom_init();
    void print_flags();
    void print_debug();
};




















class Timer {
    Registers *registers;
    MMU *mmu;
    Interrupts *interrupts;

    int gameboy_ticks = 4 * 1024 * 1024;  // 4194304

    int div = 0;
    int tac = 0;
    int tima = 0;

    void check();

   public:
    Timer(MMU *memory, Interrupts *interrupts);

    void inc();
};




















//ppu-h
class PPU {
    void render_scan_lines();
    void render_scan_line_background(bool *row_pixels);
    void render_scan_line_window();
    void render_scan_line_sprites(bool *row_pixels);

   public:
    Registers *registers;
    MMU *mmu;
    Interrupts *interrupts;
    uint8_t *scrollX;
    uint8_t *scrollY;
    uint8_t *scanline;
    uint32_t tick;

    struct Control {
        union {
            struct {
                uint8_t bgDisplay : 1;
                uint8_t spriteDisplayEnable : 1;
                uint8_t spriteSize : 1;  // True means 8x16 tiles
                uint8_t bgDisplaySelect : 1;
                uint8_t bgWindowDataSelect : 1;
                uint8_t windowEnable : 1;
                uint8_t windowDisplaySelect : 1;
                uint8_t lcdEnable : 1;
            };
        };
    } * control;

    struct Stat {
        union {
            struct {
                uint8_t mode_flag : 2;
                uint8_t coincidence_flag : 1;
                uint8_t hblank_interrupt : 1;
                uint8_t vblank_interrupt : 1;
                uint8_t oam_interrupt : 1;
                uint8_t coincidence_interrupt : 1;
            };
        };
    } * stat;

    Colour framebuffer[160 * 144];
    // WTF: This variable is unused, but removing her breaks some games
    uint8_t background[32 * 32];

    int mode = 0;
    int modeclock = 0;

    bool can_render = false;

    PPU(Registers *registers, Interrupts *interrupts, MMU *mmu);
    void step();
    void compare_ly_lyc();
};

enum ButtonFlags {
    JOYPAD_A = (1 << 0),
    JOYPAD_B = (1 << 1),
    JOYPAD_SELECT = (1 << 2),
    JOYPAD_START = (1 << 3),

    JOYPAD_RIGHT = (1 << 4),
    JOYPAD_LEFT = (1 << 5),
    JOYPAD_UP = (1 << 6),
    JOYPAD_DOWN = (1 << 7),
};

class Joypad {
    Status* status;
    MMU* mmu;
    Interrupts* interrupts;

    uint8_t joypad_state;
    int joypad_cycles = 0;

    void update_joypad_memory();

   public:
    Joypad(Status* status, Interrupts* interrupts, MMU* mmu);

    void key_press(ButtonFlags key);
    void key_release(ButtonFlags key);
    void check(int last_instr_cycles);
};




union NRx1 {
    struct {
        uint8_t length_load : 6;
        uint8_t duty : 2;
    };
    uint8_t value;
};

struct Frequency {
    union NRx3 {
        struct {
            uint8_t frequency_lsb : 8;
        };
        uint8_t value;
    } nrx3;

    union NRx4 {
        struct {
            uint8_t frequency_msb : 3;
            uint8_t empty : 3;
            uint8_t length_enable : 1;
            uint8_t trigger : 1;
        };
        uint8_t value;
    } nrx4;

    uint8_t duty = 0;
    uint16_t freq_timer = 0;
};

struct FrameSequencer {
    int frame_timer;
    int frame_sequence;

    int length_timer = 0;

    bool trigger_length = 0;
    bool trigger_envelope = 0;
    bool trigger_sweep = 0;
};

struct Envelope {
    union NRx2 {
        struct {
            uint8_t period : 3;
            uint8_t direction : 1;
            uint8_t init_vol : 4;
        };
        uint8_t value;
    } nrx2;
    int volume = 0;
    int timer = 0;
    bool enabled = false;
};

struct Wave {
    union NR30 {
        struct {
            uint8_t unused : 7;
            uint8_t dac_power : 1;
        };
        uint8_t value;
    } nr30;
    union NR31 {
        struct {
            uint16_t length_load : 8;
        };
        uint8_t value;
    } nr31;
    union NR32 {
        struct {
            uint8_t empty : 5;
            uint8_t volume : 2;
            uint8_t empty2 : 1;
        };
        uint8_t value;
    } nr32;
    FrameSequencer sequencer;
    Frequency frequency;
    uint8_t sample = 0;

    bool enabled;
};

struct Square {
    FrameSequencer sequencer;
    Envelope envelope;
    Frequency frequency;

    NRx1 nrx1;
    bool enabled;
};

struct Noise {
    union NR43 {
        struct {
            uint8_t divisor : 3;
            uint8_t width_mode : 1;
            uint8_t clock_shift : 4;
        };
        uint8_t value;
    } nr43;
    FrameSequencer sequencer;
    Envelope envelope;
    Frequency frequency;

    NRx1 nrx1;
    uint16_t lfsr;

    bool enabled;
};

class APU {
   public:
    Status *status;
    MMU *mmu;

    uint8_t duties[4][8] = {
        {0, 0, 0, 0, 0, 0, 0, 1}, {1, 0, 0, 0, 0, 0, 0, 1}, {1, 0, 0, 0, 0, 1, 1, 1}, {0, 1, 1, 1, 1, 1, 1, 0}};
    uint8_t divisor[8] = {8, 16, 32, 48, 64, 80, 96, 112};

    int audio_freq = 44100;
    int gameboy_ticks = 4 * 1024 * 1024;  // 4194304
    int sample_rate = gameboy_ticks / audio_freq;

    // Channels
    Square ch1;
    Square ch2;
    Wave wave;
    Noise noise;
    Noise ch4;

    APU(Status *status, MMU *mmu);

    void init_audio();

    uint8_t get_ch1_sample();
    uint8_t get_ch2_sample();
    uint8_t get_ch3_sample();
    uint8_t get_ch4_sample();

    uint8_t get_next_sample();

    void reset_ch1();
    void reset_ch2();
    void reset_ch3();
    void reset_ch4();

    // Actions
    void frame_sequencer_action(FrameSequencer *fs);
    bool timer_action(Frequency *frequency);
    void duty_action(Frequency *frequency);
    bool length_timer_action(Frequency *frequency, FrameSequencer *fs);
    void envelope_action(Envelope *envelope, FrameSequencer *fs);
};

void audio_callback(void *, SDL_AudioStream *, int, int);
class Renderer {
   public:
    SDL_Window *window;
    SDL_Renderer *renderer;

    SDL_Texture *viewport_texture;

    CPU *cpu;
    PPU *ppu;
    Registers *registers;
    Interrupts *interrupts;
    MMU *mmu;
    Status *status;

    // Viewport
    int viewport_width = 160;
    int viewport_height = 144;
    std::array<uint8_t, 160 * 144 * 4> viewport_pixels;
    SDL_FRect viewport_rect = {0, 0, (float)viewport_width, (float)viewport_height};
    float window_height = viewport_height;
    float window_width = viewport_width;

    int framerate_time = 1000 / 60;
    std::chrono::steady_clock::time_point startFrame;
    std::chrono::steady_clock::time_point endFrame;
    void check_framerate();

    void init_window(float window_width, float window_height);
    void draw_viewport();

   public:
    Renderer(Status *status, CPU *cpu, PPU *ppu, Registers *registers, Interrupts *interrupts, MMU *mmu);
    void render();
    virtual void init();
    virtual void draw();
};

class DebugRenderer : public Renderer {
   private:
    SDL_Texture *debug_texture;
    SDL_Texture *background_texture;
    SDL_Texture *tilemap_texture;
    SDL_Texture *spritemap_texture;

    TTF_Font *font;

    // Tilemap
    int tilemap_width = 128;
    int tilemap_height = 256;
    std::array<uint8_t, 128 * 256 * 4> tilemap_pixels;
    SDL_FRect tilemap_rect = {0, (float)viewport_height, (float)tilemap_width, (float)tilemap_height};

    // Spritemap
    int spritemap_height = 64;
    int spritemap_width = 40;
    std::array<uint8_t, 64 * 40 * 4> spritemap_pixels;
    SDL_FRect spritemap_rect = {(float)tilemap_width, (float)viewport_height, (float)spritemap_width * 2,
                                (float)spritemap_height * 2};

    // VRAM
    int background_width = 256;
    int background_height = 256;
    std::array<uint8_t, 256 * 256 * 4> background_pixels;
    SDL_FRect background_rect = {(float)(tilemap_width + spritemap_width * 2), (float)viewport_height,
                                 (float)background_width, (float)background_height};

    int window_height = viewport_height + background_height;
    int window_width = background_width + tilemap_width + spritemap_width * 2;

    void draw() override;
    void draw_background();
    void draw_tilemap();
    void draw_spritemap();
    void draw_status();
    void draw_background_overflow();

    // Helper functions
    void draw_text(int x_pop, int y_pos, std::string text);
    void draw_rectangle(int x, int y, int width, int height, Colour color);

   public:
    using Renderer::Renderer;

    void init() override;
};

class GB {
   public:
    Status status;

    Registers registers;
    MMU *mmu;
    CPU *cpu;
    PPU *ppu;
    APU *apu;
    Interrupts *interrupts;
    Timer *timer;
    Renderer *renderer;
    Joypad *joypad;
    Cartridge *cartridge;

    void init(std::string rom, bool no_bootrom = false, std::string bootrom = "", std::string save_file = "",
              bool debug = false, bool sound = false);
    void init(Cartridge *cartridge, bool no_bootrom = false, std::string bootrom = "", bool debug = false,
              bool sound = false);
    bool run_step();
    void run();
    void run_until_next_frame();
};



















int main(int argc, char *argv[]) {
    std::string rom = "";
    std::string bootrom = "";
    std::string save_file = "";
    int debug_flag = 0;
    int sound_flag = 0;
    int no_bootrom = 0;

    static struct option long_options[] = {
        {"debug", no_argument, &debug_flag, true},
        {"sound", no_argument, &sound_flag, true},
        {"no-bootrom", no_argument, &no_bootrom, true},
        {"bootrom", required_argument, 0, 'b'},
        {"rom", required_argument, 0, 'r'},
        {"load-save", required_argument, 0, 'l'},
    };

    int opt;
    int option_index = 0;
    while ((opt = getopt_long(argc, argv, "b:r:l:", long_options, &option_index)) != EOF) {
        if (-1 == opt)
            break;
        switch (opt) {
            case 0:
                /* If this option set a flag, do nothing else now. */
                if (long_options[option_index].flag != 0)
                    break;
                printf("option %s", long_options[option_index].name);

                if (optarg)
                    printf(" with arg %s", optarg);
                printf("\n");
                break;
            case 'b':
                bootrom = std::string(optarg);
                if (access(bootrom.c_str(), F_OK) == -1) {
                    std::cout << "The bootrom file doesn't exist" << std::endl;
                    exit(1);
                }
                break;
            case 'r':
                rom = std::string(optarg);
                if (access(rom.c_str(), F_OK) == -1) {
                    std::cout << "The rom file doesn't exist" << std::endl;
                    exit(1);
                }
                break;
            case 'l':
                save_file = std::string(optarg);
                if (access(save_file.c_str(), F_OK) == -1) {
                    std::cout << "The save file doesn't exist" << std::endl;
                    exit(1);
                }
                break;
            default:
                abort();
        }
    }
    if (rom.empty()) {
        std::cout << "Missing rom argument" << std::endl;
        exit(1);
    }

    if (optind < argc) {
        printf("Invalid option: ");
        while (optind < argc) printf("%s ", argv[optind++]);
        putchar('\n');
        exit(1);
    }

    GB gameboy;
    gameboy.init(rom, no_bootrom, bootrom, save_file, debug_flag, sound_flag);
    gameboy.run();

    return 0;
}














//timer.cpp
Timer::Timer(MMU* mmu, Interrupts* interrupts) {
    this->mmu = mmu;
    this->interrupts = interrupts;
}

void Timer::inc() {
    mmu->clock.t += mmu->clock.t_instr;
    mmu->clock.t %= gameboy_ticks;

    div += mmu->clock.t_instr;

    while (div >= 256) {
        div -= 256;
        mmu->timer.div++;
    }

    check();
}

void Timer::check() {
    if (mmu->timer.tac & 0x04) {
        tima += mmu->clock.t_instr;

        int threshold = 0;
        switch (mmu->timer.tac & 0x03) {
            case 0:
                threshold = 1024;
                break;
            case 1:
                threshold = 16;
                break;
            case 2:
                threshold = 64;
                break;
            case 3:
                threshold = 256;
                break;
        }
        while (tima >= threshold) {
            tima -= threshold;
            if (mmu->timer.tima == 0xFF) {
                mmu->timer.tima = mmu->read_byte(0xFF06);
                interrupts->set_interrupt_flag(INTERRUPT_TIMER);
            } else {
                mmu->timer.tima++;
            }
        }
    }
}





















//renderer.cpp
Renderer::Renderer(Status *status, CPU *cpu, PPU *gpu, Registers *registers, Interrupts *interrupts, MMU *mmu) {
    this->cpu = cpu;
    this->ppu = gpu;
    this->registers = registers;
    this->mmu = mmu;
    this->interrupts = interrupts;
    this->status = status;
}

void Renderer::init() {
    viewport_pixels.fill(0xFF);

    this->init_window(this->window_width, this->window_height);

    this->viewport_texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING,
                                               this->viewport_width, this->viewport_height);
}

void Renderer::init_window(float window_width, float window_height) {
    SDL_Init(SDL_INIT_VIDEO);

    SDL_CreateWindowAndRenderer("NoobBoy", window_width * 2, window_height * 2, 0, &this->window, &this->renderer);
    SDL_SetRenderLogicalPresentation(this->renderer, window_width, window_height,
                                     SDL_LOGICAL_PRESENTATION_INTEGER_SCALE);
    SDL_SetWindowResizable(this->window, false);

    SDL_SetWindowTitle(this->window, mmu->cartridge->rom_title.c_str());
}

void Renderer::check_framerate() {
    endFrame = std::chrono::steady_clock::now();
    auto timeTook = std::chrono::duration_cast<std::chrono::milliseconds>(endFrame - startFrame).count();
    if (timeTook < framerate_time)
        std::this_thread::sleep_for(std::chrono::milliseconds(framerate_time - timeTook));

    startFrame = std::chrono::steady_clock::now();
}

void Renderer::render() {
    this->check_framerate();

    switch (this->status->colorMode) {
        case NORMAL:
            SDL_SetTextureColorMod(viewport_texture, 255, 255, 255);
            break;
        case RETRO:
            SDL_SetTextureColorMod(viewport_texture, 155, 188, 15);
            break;
        case GRAY:
            SDL_SetTextureColorMod(viewport_texture, 224, 219, 205);
            break;
    }

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderClear(renderer);
    SDL_SetRenderTarget(renderer, viewport_texture);

    draw();

    SDL_RenderTexture(renderer, viewport_texture, NULL, &this->viewport_rect);
    SDL_RenderPresent(renderer);
}

void Renderer::draw() { draw_viewport(); }

void Renderer::draw_viewport() {
    for (int i = 0; i < 144 * 160; i++) {
        Colour colour = ppu->framebuffer[i];
        std::copy(colour.colours, colour.colours + 4, viewport_pixels.begin() + i * 4);
    }
    SDL_UpdateTexture(viewport_texture, NULL, viewport_pixels.data(), this->viewport_width * 4);
}









//register.cpp
bool Registers::is_flag_set(uint8_t flag) { return this->f & flag; }

void Registers::set_flags(uint8_t flags, bool state) { this->f = state ? (this->f | flags) : (this->f & ~flags); }

void Registers::print_flags() {
    std::cout << "Z: " << std::hex << +is_flag_set(FLAG_ZERO) << " N: " << std::hex << +is_flag_set(FLAG_SUBTRACT)
              << " H: " << std::hex << +is_flag_set(FLAG_HALF_CARRY) << " C: " << std::hex << +is_flag_set(FLAG_CARRY)
              << std::endl;
}

void Registers::print_registers() {
    std::cout << "A: " << std::hex << +a << " F: " << std::hex << +f << std::endl;
    std::cout << "B: " << std::hex << +b << " C: " << std::hex << +c << std::endl;
    std::cout << "D: " << std::hex << +d << " E: " << std::hex << +e << std::endl;
    std::cout << "H: " << std::hex << +h << " L: " << std::hex << +l << std::endl;

    std::cout << "SP: " << std::hex << +sp << std::endl;
    std::cout << "PC: " << std::hex << +pc << std::endl;
    std::cout << "\n" << std::endl;
}













//ppu.cpp
PPU::PPU(Registers* registers, Interrupts* interrupts, MMU* mmu) {
    this->registers = registers;
    this->mmu = mmu;
    this->interrupts = interrupts;

    control = (Control*)&mmu->memory[0xff40];
    stat = (Stat*)&mmu->memory[0xff41];
    scrollY = &mmu->memory[0xff42];
    scrollX = &mmu->memory[0xff43];
    scanline = &mmu->memory[0xff44];
}

void PPU::step() {
    modeclock += mmu->clock.t_instr;

    if (!control->lcdEnable) {
        mode = 0;
        if (modeclock >= 70224)
            modeclock -= 70224;
        return;
    }

    switch (mode) {
        case 0:  // HBLANK
            if (modeclock >= 204) {
                modeclock -= 204;
                mode = 2;

                *scanline += 1;
                compare_ly_lyc();

                if (*scanline == 144) {
                    mode = 1;
                    can_render = true;
                    interrupts->set_interrupt_flag(INTERRUPT_VBLANK);
                    if (stat->vblank_interrupt)
                        interrupts->set_interrupt_flag(INTERRUPT_LCD);
                } else if (stat->oam_interrupt)
                    interrupts->set_interrupt_flag(INTERRUPT_LCD);

                mmu->write_byte(0xff41, (mmu->read_byte(0xff41) & 0xFC) | (mode & 3));
            }
            break;
        case 1:  // VBLANK
            if (modeclock >= 456) {
                modeclock -= 456;
                *scanline += 1;
                compare_ly_lyc();
                if (*scanline == 153) {
                    *scanline = 0;
                    mode = 2;
                    mmu->write_byte(0xff41, (mmu->read_byte(0xff41) & 0xFC) | (mode & 3));
                    if (stat->oam_interrupt)
                        interrupts->set_interrupt_flag(INTERRUPT_LCD);
                }
            }

            break;
        case 2:  // OAM
            if (modeclock >= 80) {
                modeclock -= 80;
                mode = 3;
                mmu->write_byte(0xff41, (mmu->read_byte(0xff41) & 0xFC) | (mode & 3));
            }
            break;
        case 3:  // VRAM
            if (modeclock >= 172) {
                modeclock -= 172;
                mode = 0;
                render_scan_lines();
                mmu->write_byte(0xff41, (mmu->read_byte(0xff41) & 0xFC) | (mode & 3));

                if (stat->hblank_interrupt)
                    interrupts->set_interrupt_flag(INTERRUPT_LCD);
            }
            break;
    }
}

void PPU::compare_ly_lyc() {
    uint8_t lyc = mmu->read_byte(0xFF45);
    stat->coincidence_flag = int(lyc == *scanline);

    if (lyc == *scanline && stat->coincidence_interrupt)
        this->interrupts->set_interrupt_flag(INTERRUPT_LCD);
}

void PPU::render_scan_lines() {
    bool row_pixels[160] = {0};
    this->render_scan_line_background(row_pixels);
    this->render_scan_line_window();
    this->render_scan_line_sprites(row_pixels);
}

void PPU::render_scan_line_background(bool* row_pixels) {
    uint16_t address = 0x9800;

    if (this->control->bgDisplaySelect)
        address += 0x400;

    address += ((*this->scrollY + *this->scanline) / 8 * 32) % (32 * 32);

    uint16_t start_row_address = address;
    uint16_t end_row_address = address + 32;
    address += (*this->scrollX >> 3);

    int x = *this->scrollX & 7;
    int y = (*this->scanline + *this->scrollY) & 7;
    int pixelOffset = *this->scanline * 160;

    int pixel = 0;
    for (int i = 0; i < 21; i++) {
        uint16_t tile_address = address + i;
        if (tile_address >= end_row_address)
            tile_address = (start_row_address + tile_address % end_row_address);

        int tile = this->mmu->read_byte(tile_address);
        if (!this->control->bgWindowDataSelect && tile < 128)
            tile += 256;

        for (; x < 8; x++) {
            if (pixel >= 160)
                break;

            int colour = mmu->tiles[tile].pixels[y][x];
            framebuffer[pixelOffset++] = mmu->palette_BGP[colour];
            if (colour > 0)
                row_pixels[pixel] = true;
            pixel++;
        }
        x = 0;
    }
}

void PPU::render_scan_line_window() {
    if (!this->control->windowEnable) {
        return;
    }

    if (mmu->read_byte(0xFF4A) > *this->scanline) {
        return;
    }

    uint16_t address = 0x9800;
    if (this->control->windowDisplaySelect)
        address += 0x400;

    address += ((*this->scanline - mmu->read_byte(0xFF4A)) / 8) * 32;
    int y = (*this->scanline - mmu->read_byte(0xFF4A)) & 7;
    int x = 0;

    int pixelOffset = *this->scanline * 160;
    pixelOffset += mmu->read_byte(0xFF4B) - 7;
    for (uint16_t tile_address = address; tile_address < address + 20; tile_address++) {
        int tile = this->mmu->read_byte(tile_address);

        if (!this->control->bgWindowDataSelect && tile < 128)
            tile += 256;

        for (; x < 8; x++) {
            if (pixelOffset > sizeof(framebuffer))
                continue;
            int colour = mmu->tiles[tile].pixels[y][x];
            framebuffer[pixelOffset++] = mmu->palette_BGP[colour];
        }
        x = 0;
    }
}

void PPU::render_scan_line_sprites(bool* row_pixels) {
    int sprite_height = control->spriteSize ? 16 : 8;

    bool visible_sprites[40];
    int sprite_row_count = 0;

    for (int i = 39; i >= 0; i--) {
        auto sprite = mmu->sprites[i];

        if (!sprite.ready) {
            visible_sprites[i] = false;
            continue;
        }

        if ((sprite.y > *scanline) || ((sprite.y + sprite_height) <= *scanline)) {
            visible_sprites[i] = false;
            continue;
        }

        visible_sprites[i] = sprite_row_count++ <= 10;
    }

    for (int i = 39; i >= 0; i--) {
        if (!visible_sprites[i])
            continue;

        auto sprite = mmu->sprites[i];

        if ((sprite.x < -7) || (sprite.x >= 160))
            continue;

        // Flip vertically
        int pixel_y = *scanline - sprite.y;
        pixel_y = sprite.options.yFlip ? (7 + 8 * control->spriteSize) - pixel_y : pixel_y;

        for (int x = 0; x < 8; x++) {
            int tile_num = sprite.tile & (control->spriteSize ? 0xFE : 0xFF);
            int colour = 0;

            int x_temp = sprite.x + x;
            if (x_temp < 0 || x_temp >= 160)
                continue;

            int pixelOffset = *this->scanline * 160 + x_temp;

            // Flip horizontally
            uint8_t pixel_x = sprite.options.xFlip ? 7 - x : x;

            if (control->spriteSize && (pixel_y >= 8))
                colour = mmu->tiles[tile_num + 1].pixels[pixel_y - 8][pixel_x];
            else
                colour = mmu->tiles[tile_num].pixels[pixel_y][pixel_x];

            // Black is transparent
            if (!colour)
                continue;

            if (!row_pixels[x_temp] || !sprite.options.renderPriority)
                framebuffer[pixelOffset] = sprite.colourPalette[colour];
        }
    }
}
















//mmu.cpp
MMU::MMU(Cartridge *cartridge) { this->cartridge = cartridge; }

void MMU::load_boot_rom(std::string location) {
    std::ifstream DMG_ROM(location, std::ios::binary);
    DMG_ROM.seekg(0, std::ios::end);
    long size = DMG_ROM.tellg();
    DMG_ROM.seekg(0, std::ios::beg);
    DMG_ROM.read((char *)memory, 0x100);
}

void MMU::load_default_boot_rom() { std::copy(noobboy_boot_rom, noobboy_boot_rom + sizeof(noobboy_boot_rom), memory); }

void MMU::save_game_state() { cartridge->write_save_state(); }

void MMU::UpdateTile(uint16_t laddress, uint8_t value) {
    uint16_t address = laddress & 0xFFFE;

    uint16_t tile = (address >> 4) & 511;
    uint16_t y = (address >> 1) & 7;

    uint8_t bitIndex;
    for (uint8_t x = 0; x < 8; x++) {
        bitIndex = 1 << (7 - x);

        tiles[tile].pixels[y][x] = ((memory[address] & bitIndex) ? 1 : 0) + ((memory[address + 1] & bitIndex) ? 2 : 0);
    }
}

void MMU::UpdateSprite(uint16_t laddress, uint8_t value) {
    uint16_t address = laddress - 0xFE00;
    Sprite *sprite = &sprites[address >> 2];
    sprite->ready = false;
    switch (address & 3) {
        case 0:
            sprite->y = value - 16;
            break;
        case 1:
            sprite->x = value - 8;
            break;
        case 2:
            sprite->tile = value;
            break;
        case 3:
            sprite->options.value = value;
            sprite->colourPalette = (sprite->options.paletteNumber) ? palette_OBP1 : palette_OBP0;
            sprite->ready = true;
            break;
    }
}

void MMU::UpdatePalette(Colour *palette, uint8_t value) {
    palette[0] = palette_colours[value & 0x3];
    palette[1] = palette_colours[(value >> 2) & 0x3];
    palette[2] = palette_colours[(value >> 4) & 0x3];
    palette[3] = palette_colours[(value >> 6) & 0x3];
}

uint8_t MMU::read_byte(uint16_t address) {
    if (address == 0xff00) {
        switch (memory[0xff00] & 0x30) {  // Mask `00110000` to check which SELECT
            case 0x10:
                return (uint8_t)(joypad & 0x0F) | 0x10;
            case 0x20:
                return (uint8_t)(joypad >> 4) & 0x0F | 0x20;
            default:
                return 0xFF;
        }
    }

    // Timers
    else if (address == 0xff04)
        return timer.div;
    else if (address == 0xff05)
        return timer.tima;
    else if (address == 0xff06)
        return timer.tma;
    else if (address == 0xff07)
        return timer.tac;

    if (address == 0xff0f)
        return memory[0xFF0F];

    if (address < 0x100 && !romDisabled)
        return memory[address];

    // Switchable ROM banks
    if (address < 0x8000)
        return cartridge->mbc_read(address);

    // Switchable RAM banks
    if (address >= 0xA000 && address <= 0xBFFF)
        return cartridge->mbc_read(address);

    return memory[address];
}

void MMU::write_byte(uint16_t address, uint8_t value) {
    if (address == 0xFF40) {
        memory[address] = value;
        if (!(value & (1 << 7))) {
            memory[0xFF44] = 0x00;
            memory[0xFF41] &= 0x7C;
        }
    }

    if (address >= 0xFEA0 && address <= 0xFEFF)  // Writing in unused area
        return;

    // Copy Sprites from ROM to RAM (OAM)
    if (address == 0xFF46)
        for (uint16_t i = 0; i < 160; i++) write_byte(0xFE00 + i, read_byte((value << 8) + i));

    if (address == 0xff50)
        romDisabled = true;

    // Timers
    else if (address == 0xff04)
        timer.div = 0;
    else if (address == 0xff05)
        timer.tima = value;
    else if (address == 0xff06)
        timer.tma = value;
    else if (address == 0xff07)
        timer.tac = value;

    // Update colour palette
    else if (address == 0xff47)
        UpdatePalette(palette_BGP, value);
    else if (address == 0xff48)
        UpdatePalette(palette_OBP0, value);
    else if (address == 0xff49)
        UpdatePalette(palette_OBP1, value);

    // Switchable ROM banks
    if (address < 0x8000)
        cartridge->mbc_write(address, value);
    else if (address >= 0xA000 && address < 0xC000)
        cartridge->mbc_write(address, value);
    else
        memory[address] = value;

    if (address >= 0x8000 && address < 0x9800)
        UpdateTile(address, value);

    if (address >= 0xFE00 && address <= 0xFE9F)
        UpdateSprite(address, value);
}

uint16_t MMU::read_short(uint16_t address) { return read_byte(address) | (read_byte(address + 1) << 8); }

void MMU::write_short(uint16_t address, uint16_t value) {
    write_byte(address, (uint8_t)(value & 0x00ff));
    write_byte(address + 1, (uint8_t)((value & 0xff00) >> 8));
}

void MMU::write_short_stack(uint16_t *sp, uint16_t value) {
    *sp -= 2;
    write_short(*sp, value);
}

uint16_t MMU::read_short_stack(uint16_t *sp) {
    uint16_t value = read_short(*sp);
    *sp += 2;

    return value;
}














//mbc.cpp
MBC::MBC(uint8_t *rom) { this->rom = rom; };
MBC::MBC(uint8_t *rom, uint8_t *ram, int rom_banks_count, int ram_banks_count) {
    this->rom = rom;
    this->ram = ram;
    this->rom_banks_count = rom_banks_count;
    this->ram_banks_count = ram_banks_count;
};

uint8_t MBC0::read_byte(uint16_t address) {
    if (address < 0x8000)
        return rom[address];

    return 0;
}

uint8_t MBC1::read_byte(uint16_t address) {
    if (address < 0x4000) {
        int bank = mode * (ram_bank << 5) % rom_banks_count;
        return rom[bank * 0x4000 + address];
    } else if (address < 0x8000) {
        int bank = ((ram_bank << 5) | rom_bank) % rom_banks_count;
        return rom[bank * 0x4000 + address - 0x4000];
    } else if (address >= 0xA000 && address < 0xC000) {
        if (ram_enabled) {
            int bank = mode * ram_bank % ram_banks_count;
            return ram[bank * 0x2000 + address - 0xA000];
        }
    }
    return 0xFF;
}

void MBC1::write_byte(uint16_t address, uint8_t value) {
    if (address < 0x2000) {
        ram_enabled = (value & 0x0F) == 0x0A;
    } else if (address < 0x4000) {
        value &= 0x1F;
        if (value == 0)
            value = 1;
        rom_bank = value;
    } else if (address < 0x6000) {
        ram_bank = value & 0x3;
    } else if (address < 0x8000) {
        mode = value & 0x1;
    } else if (address >= 0xA000 && address < 0xC000) {
        if (ram_enabled) {
            int bank = (ram_bank * mode) % ram_banks_count;
            ram[bank * 0x2000 + address - 0xA000] = value;
        }
    }
}

uint8_t MBC2::read_byte(uint16_t address) {
    if (address < 0x4000)
        return rom[address];
    else if (address < 0x8000)
        return rom[rom_bank * 0x4000 + address - 0x4000];
    else if (address >= 0xA000 && address < 0xC000) {
        if (ram_enabled)
            return ram[ram_bank * 0x2000 + address - 0xA000];
    }

    return 0;
}

void MBC2::write_byte(uint16_t address, uint8_t value) {
    if (address < 0x2000) {
        if ((address & 0x0100) == 0)
            ram_enabled = value == 0x0a;
    } else if (address < 0x4000) {
        if ((address & 0x0100) != 0)
            rom_bank = value;
    } else if (address >= 0xA000 && address < 0xC000) {
        if (ram_enabled)
            ram[ram_bank * 0x2000 + address - 0xA000] = value;
    }
}

uint8_t MBC3::read_byte(uint16_t address) {
    if (address < 0x4000)
        return rom[address];
    else if (address < 0x8000)
        return rom[rom_bank * 0x4000 + address - 0x4000];
    else if (address >= 0xA000 && address < 0xC000) {
        if (ram_enabled) {
            if (ram_bank <= 0x03)
                return ram[ram_bank * 0x2000 + address - 0xA000];
        }
    }

    return 0;
}

void MBC3::write_byte(uint16_t address, uint8_t value) {
    if (address < 0x2000)
        ram_enabled = (value & 0x0f) == 0x0a;
    else if (address < 0x4000) {
        rom_bank = value & 0x7f;
        if (rom_bank == 0x00)
            rom_bank = 0x01;
    } else if (address < 0x6000)
        ram_bank = value & 0x0f;
    else if (address >= 0xA000 && address < 0xC000) {
        if (ram_enabled) {
            if (ram_bank <= 0x03)
                ram[ram_bank * 0x2000 + address - 0xA000] = value;
        }
    }
}

uint8_t MBC5::read_byte(uint16_t address) {
    if (address < 0x4000)
        return rom[address];
    else if (address < 0x8000)
        return rom[rom_bank * 0x4000 + address - 0x4000];
    else if (address >= 0xA000 && address < 0xC000) {
        if (ram_enabled)
            return ram[ram_bank * 0x2000 + address - 0xA000];
    }

    return 0;
}

void MBC5::write_byte(uint16_t address, uint8_t value) {
    if (address < 0x2000)
        ram_enabled = (value & 0x0f) == 0x0a;
    else if (address < 0x3000)
        rom_bank = (rom_bank & 0x100) | value;
    else if (address < 0x4000)
        rom_bank = (rom_bank & 0xff) | ((value & 0x01) << 8);
    else if (address < 0x6000)
        ram_bank = (value & 0x0f) % ram_banks_count;
    else if (address >= 0xA000 && address < 0xC000) {
        if (ram_enabled)
            ram[ram_bank * 0x2000 + address - 0xA000] = value;
    }
}




















//joypad.cpp
Joypad::Joypad(Status* status, Interrupts* interrupts, MMU* mmu) {
    this->interrupts = interrupts;
    this->mmu = mmu;
    this->status = status;
}

void Joypad::key_press(ButtonFlags key) { this->joypad_state = mmu->joypad & ~(0xFF & key); }

void Joypad::key_release(ButtonFlags key) { this->joypad_state = mmu->joypad | (0xFF & key); }
void Joypad::update_joypad_memory() {
    if (this->joypad_state) {
        mmu->joypad = this->joypad_state;
        this->joypad_state = 0;
        interrupts->set_interrupt_flag(INTERRUPT_JOYPAD);
    }
}

void Joypad::check(int last_instr_cycles) {
    joypad_cycles += last_instr_cycles;
    if (!status->isPaused) {
        if (joypad_cycles < 65536)
            return;
        joypad_cycles -= 65536;
    }

    SDL_Event event;
    SDL_PollEvent(&event);
    switch (event.type) {
        case SDL_EVENT_KEY_UP:
            switch (event.key.key) {
                case SDLK_RIGHT:
                    key_release(JOYPAD_RIGHT);
                    break;
                case SDLK_LEFT:
                    key_release(JOYPAD_LEFT);
                    break;
                case SDLK_UP:
                    key_release(JOYPAD_UP);
                    break;
                case SDLK_DOWN:
                    key_release(JOYPAD_DOWN);
                    break;
                case SDLK_Z:
                    key_release(JOYPAD_A);
                    break;
                case SDLK_X:
                    key_release(JOYPAD_B);
                    break;
                case SDLK_SPACE:
                    key_release(JOYPAD_START);
                    break;
                case SDLK_RETURN:
                    key_release(JOYPAD_SELECT);
                    break;
                case SDLK_C:
                    status->colorMode = (1 + status->colorMode) % 3;
                    break;
                case SDLK_P:
                    if (status->debug)
                        status->isPaused = !status->isPaused;
                    break;
                case SDLK_S:
                    mmu->save_game_state();
                    break;
                case SDLK_N:
                    if (status->debug)
                        status->doStep = true;
                    break;
                case SDLK_M:
                    status->soundEnabled = !status->soundEnabled;
                    break;
            }
            break;
        case SDL_EVENT_KEY_DOWN:
            switch (event.key.key) {
                case SDLK_RIGHT:
                    key_press(JOYPAD_RIGHT);
                    break;
                case SDLK_LEFT:
                    key_press(JOYPAD_LEFT);
                    break;
                case SDLK_UP:
                    key_press(JOYPAD_UP);
                    break;
                case SDLK_DOWN:
                    key_press(JOYPAD_DOWN);
                    break;
                case SDLK_Z:
                    key_press(JOYPAD_A);
                    break;
                case SDLK_X:
                    key_press(JOYPAD_B);
                    break;
                case SDLK_SPACE:
                    key_press(JOYPAD_START);
                    break;
                case SDLK_RETURN:
                    key_press(JOYPAD_SELECT);
                    break;
                case SDLK_ESCAPE:
                    status->isRunning = false;
                    break;
            }
            break;
        case SDL_EVENT_QUIT:
            this->status->isRunning = false;
            exit(0);
            break;
    }
    update_joypad_memory();
}















//interrupts.cpp
Interrupts::Interrupts(Registers *registers, MMU *mmu) {
    this->mmu = mmu;
    this->registers = registers;
}

void Interrupts::set_master_flag(bool state) { this->IME = (int(state) << 0); }

bool Interrupts::is_master_enabled() { return this->IME & 1U; }

void Interrupts::set_interrupt_flag(uint8_t flag) {
    uint8_t IF_value = mmu->read_byte(0xFF0F);
    IF_value |= flag;
    return mmu->write_byte(0xFF0F, IF_value);
}

void Interrupts::unset_interrupt_flag(uint8_t flag) {
    uint8_t IF_value = mmu->read_byte(0xFF0F);
    IF_value &= ~flag;
    return mmu->write_byte(0xFF0F, IF_value);
}

bool Interrupts::is_interrupt_enabled(uint8_t flag) { return (mmu->read_byte(0xFFFF) & flag); }

bool Interrupts::is_interrupt_flag_set(uint8_t flag) { return (mmu->read_byte(0xFF0F) & flag); }

bool Interrupts::check() {
    if (mmu->read_byte(0xFFFF) & mmu->read_byte(0xFF0F) & 0x0F)
        mmu->is_halted = false;

    if (!this->is_master_enabled())
        return false;

    // Check if VBLANK
    if (this->is_interrupt_enabled(INTERRUPT_VBLANK) && this->is_interrupt_flag_set(INTERRUPT_VBLANK)) {
        this->trigger_interrupt(INTERRUPT_VBLANK, 0x40);
        return true;
    }

    // Check if LCD
    if (this->is_interrupt_enabled(INTERRUPT_LCD) && this->is_interrupt_flag_set(INTERRUPT_LCD)) {
        this->trigger_interrupt(INTERRUPT_LCD, 0x48);
        return true;
    }

    // Check if TIMER
    if (this->is_interrupt_enabled(INTERRUPT_TIMER) && this->is_interrupt_flag_set(INTERRUPT_TIMER)) {
        this->trigger_interrupt(INTERRUPT_TIMER, 0x50);
        return true;
    }

    // Check if JOYPAD
    if (this->is_interrupt_enabled(INTERRUPT_JOYPAD) && this->is_interrupt_flag_set(INTERRUPT_JOYPAD)) {
        this->trigger_interrupt(INTERRUPT_JOYPAD, 0x60);
        return true;
    }

    return false;
}

void Interrupts::trigger_interrupt(InterruptFlags interrupt, uint8_t jump_pc) {
    this->mmu->write_short_stack(&registers->sp, this->registers->pc);
    this->registers->pc = jump_pc;
    this->set_master_flag(false);
    this->unset_interrupt_flag(interrupt);
    mmu->is_halted = false;

    mmu->clock.t_instr = 20;
}





















//instructions.cpp
InstructionSet::InstructionSet(Registers *registers, Interrupts *interrupts, MMU *mmu) {
    this->registers = registers;
    this->mmu = mmu;
    this->interrupts = interrupts;
}
void InstructionSet::execute(uint8_t opcode) {
    mmu->clock.t_instr += instructionTicks[opcode];

    switch (opcode) {
        case 0x00:  // NOP
            break;
        case 0x01:  // LD BC, nn
            registers->bc = mmu->read_short(registers->pc);
            registers->pc += 2;
            break;
        case 0x02:  // LD (BC), A
            mmu->write_byte(registers->bc, registers->a);
            break;
        case 0x03:  // INC BC
            registers->bc++;
            break;
        case 0x04:  // INC B
            inc(&registers->b);
            break;
        case 0x05:  // DEC B
            dec(&registers->b);
            break;
        case 0x06:  // LD B, n
            registers->b = mmu->read_byte(registers->pc++);
            break;
        case 0x07:  // RLCA
            rlc(&registers->a);
            registers->set_flags(FLAG_ZERO, false);
            break;
        case 0x08:  // LD (nn), SP
            mmu->write_short(mmu->read_short(registers->pc), registers->sp);
            registers->pc += 2;
            break;
        case 0x09:  // ADD HL, BC
            add(&registers->hl, registers->bc);
            break;
        case 0x0A:  // LD A, (BC)
            registers->a = mmu->read_byte(registers->bc);
            break;
        case 0x0B:  // DEC BC
            registers->bc--;
            break;
        case 0x0C:  // INC C
            inc(&registers->c);
            break;
        case 0x0D:  // DEC C
            dec(&registers->c);
            break;
        case 0x0E:  // LD C, n
            registers->c = mmu->read_byte(registers->pc++);
            break;
        case 0x0F:  // RRCA
            rrc(&registers->a);
            registers->set_flags(FLAG_ZERO, false);
            break;
        case 0x10:  // STOP
            break;
        case 0x11:  // LD DE, nn
            registers->de = mmu->read_short(registers->pc);
            registers->pc += 2;
            break;
        case 0x12:  // LD (DE), A
            mmu->write_byte(registers->de, registers->a);
            break;
        case 0x13:  // INC DE
            registers->de++;
            break;
        case 0x14:  // INC D
            inc(&registers->d);
            break;
        case 0x15:  // DEC D
            dec(&registers->d);
            break;
        case 0x16:  // LD D, n
            registers->d = mmu->read_byte(registers->pc++);
            break;
        case 0x17:  // RLA
            rl(&registers->a);
            registers->set_flags(FLAG_ZERO, false);
            break;
        case 0x18:  // JR nn
        {
            uint8_t operand = mmu->read_byte(registers->pc++);
            registers->pc += (int8_t)(operand);
        } break;
        case 0x19:  // ADD HL, DE
            add(&registers->hl, registers->de);
            break;
        case 0x1A:  // LD A, (DE)
            registers->a = mmu->read_byte(registers->de);
            break;
        case 0x1B:  // DEC DE
            registers->de--;
            break;
        case 0x1C:  // INC E
            inc(&registers->e);
            break;
        case 0x1D:  // DEC E
            dec(&registers->e);
            break;
        case 0x1E:  // LD E, n
            registers->e = mmu->read_byte(registers->pc++);
            break;
        case 0x1F:  // RRA
            rr(&registers->a);
            registers->set_flags(FLAG_ZERO, false);
            break;
        case 0x20:  // JR NZ, *
            jump_add(!registers->is_flag_set(FLAG_ZERO));
            break;
        case 0x21:  // LD HL, nn
            registers->hl = mmu->read_short(registers->pc);
            registers->pc += 2;
            break;
        case 0x22:  // LD (HLI), A | LD (HL+), A | LDI (HL), A
            mmu->write_byte(registers->hl++, registers->a);
            break;
        case 0x23:  // INC HL
            registers->hl++;
            break;
        case 0x24:  // INC H
            inc(&registers->h);
            break;
        case 0x25:  // DEC H
            dec(&registers->h);
            break;
        case 0x26:  // LD H, n
            registers->h = mmu->read_byte(registers->pc++);
            break;
        case 0x27:  // DAA
        {
            uint16_t value = registers->a;

            if (registers->is_flag_set(FLAG_SUBTRACT)) {
                if (registers->is_flag_set(FLAG_CARRY)) {
                    value -= 0x60;
                }

                if (registers->is_flag_set(FLAG_HALF_CARRY)) {
                    value -= 0x6;
                }
            } else {
                if (registers->is_flag_set(FLAG_CARRY) || value > 0x99) {
                    value += 0x60;
                    registers->set_flags(FLAG_CARRY, true);
                }

                if (registers->is_flag_set(FLAG_HALF_CARRY) || (value & 0xF) > 0x9) {
                    value += 0x6;
                }
            }
            registers->a = value;

            registers->set_flags(FLAG_ZERO, !registers->a);
            registers->set_flags(FLAG_HALF_CARRY, false);
            break;
        }
        case 0x28:  // JR Z, *
            jump_add(registers->is_flag_set(FLAG_ZERO));
            break;
        case 0x29:  // ADD HL, HL
            add(&registers->hl, registers->hl);
            break;
        case 0x2A:  // LD A, (HL+)
            registers->a = mmu->read_byte(registers->hl++);
            break;
        case 0x2B:  // DEC HL
            registers->hl--;
            break;
        case 0x2C:  // INC L
            inc(&registers->l);
            break;
        case 0x2D:  // DEC L
            dec(&registers->l);
            break;
        case 0x2E:  // LD L, n
            registers->l = mmu->read_byte(registers->pc++);
            break;
        case 0x2F:  // CPL
            registers->a = ~registers->a;
            registers->set_flags(FLAG_SUBTRACT | FLAG_HALF_CARRY, true);
            break;
        case 0x30:  // JR NC, *
            jump_add(!registers->is_flag_set(FLAG_CARRY));
            break;
        case 0x31:  // LD SP, nn
            registers->sp = mmu->read_short(registers->pc);
            registers->pc += 2;
            break;
        case 0x32:  // LD (HLD), A | LD (HL-), A | LDD (HL), A
            mmu->write_byte(registers->hl--, registers->a);
            break;
        case 0x33:  // INC SP
            registers->sp++;
            break;
        case 0x35:  // DEC (HL)
        {
            uint8_t tmp_val = mmu->read_byte(registers->hl);
            dec(&tmp_val);
            mmu->write_byte(registers->hl, tmp_val);
            break;
        }
        case 0x34:  // INC (HL)
        {
            uint8_t tmp_val = mmu->read_byte(registers->hl);
            inc(&tmp_val);
            mmu->write_byte(registers->hl, tmp_val);
            break;
        }
        case 0x36:  // LD (HL), n
            mmu->write_byte(registers->hl, mmu->read_byte(registers->pc++));
            break;
        case 0x37:  // SCF
            registers->set_flags(FLAG_CARRY, true);
            registers->set_flags(FLAG_SUBTRACT | FLAG_HALF_CARRY, false);
            break;
        case 0x38:  // JR C, *
            jump_add(registers->is_flag_set(FLAG_CARRY));
            break;
        case 0x39:  // ADD HL, SP
            add(&registers->hl, registers->sp);
            break;
        case 0x3A:  // LD A, (HL-)
            registers->a = mmu->read_byte(registers->hl--);
            break;
        case 0x3B:  // DEC SP
            registers->sp--;
            break;
        case 0x3C:  // INC A
            inc(&registers->a);
            break;
        case 0x3D:  // DEC A
            dec(&registers->a);
            break;
        case 0x3E:  // LD A, n
            registers->a = mmu->read_byte(registers->pc++);
            break;
        case 0x3F:  // CCF
            registers->set_flags(FLAG_CARRY, !registers->is_flag_set(FLAG_CARRY));

            registers->set_flags(FLAG_SUBTRACT | FLAG_HALF_CARRY, false);
            break;
        case 0x40:  // LD B, B
            break;
        case 0x41:  // LD B, C
            registers->b = registers->c;
            break;
        case 0x42:  // LD B, D
            registers->b = registers->d;
            break;
        case 0x43:  // LD B, E
            registers->b = registers->e;
            break;
        case 0x44:  // LD B, H
            registers->b = registers->h;
            break;
        case 0x45:  // LD B, L
            registers->b = registers->l;
            break;
        case 0x46:  // LD B, (HL)
            registers->b = mmu->read_byte(registers->hl);
            break;
        case 0x47:  // LD B, A
            registers->b = registers->a;
            break;
        case 0x48:  // LD C, B
            registers->c = registers->b;
            break;
        case 0x49:  // LD C, C
            break;
        case 0x4A:  // LD C, D
            registers->c = registers->d;
            break;
        case 0x4B:  // LD C, E
            registers->c = registers->e;
            break;
        case 0x4C:  // LD C, H
            registers->c = registers->h;
            break;
        case 0x4D:  // LD C, L
            registers->c = registers->l;
            break;
        case 0x4E:  // LD C, (HL)
            registers->c = mmu->read_byte(registers->hl);
            break;
        case 0x4F:  // LD C, A
            registers->c = registers->a;
            break;
        case 0x50:  // LD D, B
            registers->d = registers->b;
            break;
        case 0x51:  // LD D, C
            registers->d = registers->c;
            break;
        case 0x52:  // LD D, D
            break;
        case 0x53:  // LD D, E
            registers->d = registers->e;
            break;
        case 0x54:  // LD D, H
            registers->d = registers->h;
            break;
        case 0x55:  // LD D, L
            registers->d = registers->l;
            break;
        case 0x56:  // LD D, (HL)
            registers->d = mmu->read_byte(registers->hl);
            break;
        case 0x57:  // LD D, A
            registers->d = registers->a;
            break;
        case 0x58:  // LD E, B
            registers->e = registers->b;
            break;
        case 0x59:  // LD E, C
            registers->e = registers->c;
            break;
        case 0x5A:  // LD E, D
            registers->e = registers->d;
            break;
        case 0x5B:  // LD E, E
            break;
        case 0x5C:  // LD E, H
            registers->e = registers->h;
            break;
        case 0x5D:  // LD E, L
            registers->e = registers->l;
            break;
        case 0x5E:  // LD E, (HL)
            registers->e = mmu->read_byte(registers->hl);
            break;
        case 0x5F:  // LD E, A
            registers->e = registers->a;
            break;
        case 0x60:  // LD H, B
            registers->h = registers->b;
            break;
        case 0x61:  // LD H, C
            registers->h = registers->c;
            break;
        case 0x62:  // LD H, D
            registers->h = registers->d;
            break;
        case 0x63:  // LD H, E
            registers->h = registers->e;
            break;
        case 0x64:  // LD H, H
            break;
        case 0x65:  // LD H, L
            registers->h = registers->l;
            break;
        case 0x66:  // LD H, (HL)
            registers->h = mmu->read_byte(registers->hl);
            break;
        case 0x67:  // LD H, A
            registers->h = registers->a;
            break;
        case 0x68:  // LD L, B
            registers->l = registers->b;
            break;
        case 0x69:  // LD L, C
            registers->l = registers->c;
            break;
        case 0x6A:  // LD L, D
            registers->l = registers->d;
            break;
        case 0x6B:  // LD L, E
            registers->l = registers->e;
            break;
        case 0x6C:  // LD L, H
            registers->l = registers->h;
            break;
        case 0x6D:  // LD L, L
            break;
        case 0x6E:  // LD L, (HL)
            registers->l = mmu->read_byte(registers->hl);
            break;
        case 0x6F:  // LD L, A
            registers->l = registers->a;
            break;
        case 0x70:  // LD (HL), B
            mmu->write_byte(registers->hl, registers->b);
            break;
        case 0x71:  // LD (HL), C
            mmu->write_byte(registers->hl, registers->c);
            break;
        case 0x72:  // LD (HL), D
            mmu->write_byte(registers->hl, registers->d);
            break;
        case 0x73:  // LD (HL), E
            mmu->write_byte(registers->hl, registers->e);
            break;
        case 0x74:  // LD (HL), H
            mmu->write_byte(registers->hl, registers->h);
            break;
        case 0x75:  // LD (HL), L
            mmu->write_byte(registers->hl, registers->l);
            break;
        case 0x76:  // HALT
            if (!interrupts->is_master_enabled() && (mmu->read_byte(0xFF0F) & mmu->read_byte(0xFFFF) & 0x1F)) {
                mmu->trigger_halt_bug = true;
                mmu->is_halted = false;
            } else
                mmu->is_halted = true;
            break;
        case 0x77:  // LD (HL), A
            mmu->write_byte(registers->hl, registers->a);
            break;
        case 0x78:  // LD A, B
            registers->a = registers->b;
            break;
        case 0x79:  // LD A, C
            registers->a = registers->c;
            break;
        case 0x7A:  // LD A, D
            registers->a = registers->d;
            break;
        case 0x7B:  // LD A, E
            registers->a = registers->e;
            break;
        case 0x7C:  // LD A, H
            registers->a = registers->h;
            break;
        case 0x7D:  // LD A, L
            registers->a = registers->l;
            break;
        case 0x7E:  // LD A, (HL)
            registers->a = mmu->read_byte(registers->hl);
            break;
        case 0x7F:  // LD A, A
            break;
        case 0x80:  // ADD A, B
            add(&registers->a, registers->b);
            break;
        case 0x81:  // ADD A, C
            add(&registers->a, registers->c);
            break;
        case 0x82:  // ADD A, D
            add(&registers->a, registers->d);
            break;
        case 0x83:  // ADD A, E
            add(&registers->a, registers->e);
            break;
        case 0x84:  // ADD A, H
            add(&registers->a, registers->h);
            break;
        case 0x85:  // ADD A, L
            add(&registers->a, registers->l);
            break;
        case 0x86:  // ADD A, (HL)
            add(&registers->a, mmu->read_byte(registers->hl));
            break;
        case 0x87:  // ADD A, A
            add(&registers->a, registers->a);
            break;
        case 0x88:  // ADC A, B
            adc(registers->b);
            break;
        case 0x89:  // ADC A, C
            adc(registers->c);
            break;
        case 0x8A:  // ADC A, D
            adc(registers->d);
            break;
        case 0x8B:  // ADC A, E
            adc(registers->e);
            break;
        case 0x8C:  // ADC A, H
            adc(registers->h);
            break;
        case 0x8D:  // ADC A, L
            adc(registers->l);
            break;
        case 0x8E:  // ADC A, (HL)
            adc(mmu->read_byte(registers->hl));
            break;
        case 0x8F:  // ADC A, A
            adc(registers->a);
            break;
        case 0x90:  // SUB B
            sub(registers->b);
            break;
        case 0x91:  // SUB C
            sub(registers->c);
            break;
        case 0x92:  // SUB D
            sub(registers->d);
            break;
        case 0x93:  // SUB E
            sub(registers->e);
            break;
        case 0x94:  // SUB H
            sub(registers->h);
            break;
        case 0x95:  // SUB L
            sub(registers->l);
            break;
        case 0x96:  // SUB (HL)
            sub(mmu->read_byte(registers->hl));
            break;
        case 0x97:  // SUB A
            sub(registers->a);
            break;
        case 0x98:  // SBC A, B
            sbc(registers->b);
            break;
        case 0x99:  // SBC A, C
            sbc(registers->c);
            break;
        case 0x9A:  // SBC A, D
            sbc(registers->d);
            break;
        case 0x9B:  // SBC A, E
            sbc(registers->e);
            break;
        case 0x9C:  // SBC A, H
            sbc(registers->h);
            break;
        case 0x9D:  // SBC A, L
            sbc(registers->l);
            break;
        case 0x9E:  // SBC A, (HL)
            sbc(mmu->read_byte(registers->hl));
            break;
        case 0x9F:  // SBC A, A
            sbc(registers->a);
            break;
        case 0xA0:  // AND B
            and_(registers->b);
            break;
        case 0xA1:  // AND C
            and_(registers->c);
            break;
        case 0xA2:  // AND D
            and_(registers->d);
            break;
        case 0xA3:  // AND E
            and_(registers->e);
            break;
        case 0xA4:  // AND H
            and_(registers->h);
            break;
        case 0xA5:  // AND l
            and_(registers->l);
            break;
        case 0xA6:  // AND (HL)
            and_(mmu->read_byte(registers->hl));
            break;
        case 0xA7:  // AND A
            and_(registers->a);
            break;
        case 0xA8:  // XOR B
            xor_(registers->b);
            break;
        case 0xA9:  // XOR C
            xor_(registers->c);
            break;
        case 0xAA:  // XOR D
            xor_(registers->d);
            break;
        case 0xAB:  // XOR E
            xor_(registers->e);
            break;
        case 0xAC:  // XOR H
            xor_(registers->h);
            break;
        case 0xAD:  // XOR L
            xor_(registers->l);
            break;
        case 0xAE:  // XOR (HL)
            xor_(mmu->read_byte(registers->hl));
            break;
        case 0xAF:  // XOR A
            xor_(registers->a);
            break;
        case 0xB0:  // OR B
            or_(registers->b);
            break;
        case 0xB1:  // OR C
            or_(registers->c);
            break;
        case 0xB2:  // OR D
            or_(registers->d);
            break;
        case 0xB3:  // OR E
            or_(registers->e);
            break;
        case 0xB4:  // OR H
            or_(registers->h);
            break;
        case 0xB5:  // OR L
            or_(registers->l);
            break;
        case 0xB6:  // OR (HL)
            or_(mmu->read_byte(registers->hl));
            break;
        case 0xB7:  // OR A
            or_(registers->a);
            break;
        case 0xB8:  // CP B
            cp(registers->b);
            break;
        case 0xB9:  // CP C
            cp(registers->c);
            break;
        case 0xBA:  // CP D
            cp(registers->d);
            break;
        case 0xBB:  // CP E
            cp(registers->e);
            break;
        case 0xBC:  // CP H
            cp(registers->h);
            break;
        case 0xBD:  // CP L
            cp(registers->l);
            break;
        case 0xBE:  // CP (HL)
            cp(mmu->read_byte(registers->hl));
            break;
        case 0xBF:  // CP A
            cp(registers->a);
            break;
        case 0xC0:  // RET NZ
            ret(!registers->is_flag_set(FLAG_ZERO));
            break;
        case 0xC1:  // POP BC
            registers->bc = mmu->read_short_stack(&registers->sp);
            break;
        case 0xC2:  // JP NZ, nn
            jump(!registers->is_flag_set(FLAG_ZERO));
            break;
        case 0xC3:  // JP nn
            registers->pc = mmu->read_short(registers->pc);
            break;
        case 0xC4:  // CALL NZ, nn
            call(!registers->is_flag_set(FLAG_ZERO));
            break;
        case 0xC5:  // PUSH BC
            mmu->write_short_stack(&registers->sp, registers->bc);
            break;
        case 0xC6:  // ADD A, n
            add(&registers->a, mmu->read_byte(registers->pc++));
            break;
        case 0xC7:  // RST $00
            mmu->write_short_stack(&registers->sp, registers->pc++);
            registers->pc = 0x0000;
            break;
        case 0xC8:  // RET Z
            ret(registers->is_flag_set(FLAG_ZERO));
            break;
        case 0xC9:  // RET
            registers->pc = mmu->read_short_stack(&registers->sp);
            break;
        case 0xCA:  // JP Z, nn
            jump(registers->is_flag_set(FLAG_ZERO));
            break;
        case 0xCB:
            extended_execute(mmu->read_byte(registers->pc++));
            // registers->pc++;
            break;
        case 0xCC:  // CALL Z, nn
            call(registers->is_flag_set(FLAG_ZERO));
            break;

        case 0xCD:  // CALL nn
        {
            uint16_t operand = mmu->read_short(registers->pc);
            registers->pc += 2;
            mmu->write_short_stack(&registers->sp, registers->pc);
            registers->pc = operand;
        } break;
        case 0xCE:  // ADC A, n
            adc(mmu->read_byte(registers->pc++));
            break;
        case 0xCF:  // RST $08
            mmu->write_short_stack(&registers->sp, registers->pc++);
            registers->pc = 0x0008;
            break;
        case 0xD0:  // RET NC
            ret(!registers->is_flag_set(FLAG_CARRY));
            break;
        case 0xD1:  // POP DE
            registers->de = mmu->read_short_stack(&registers->sp);
            break;
        case 0xD2:  // JP NC, nn
            jump(!registers->is_flag_set(FLAG_CARRY));
            break;
        case 0xD4:  // CALL NC, nn
            call(!registers->is_flag_set(FLAG_CARRY));
            break;
        case 0xD5:  // PUSH DE
            mmu->write_short_stack(&registers->sp, registers->de);
            break;
        case 0xD6:  // SUB n
            sub(mmu->read_byte(registers->pc++));
            break;
        case 0xD7:  // RST $10
            mmu->write_short_stack(&registers->sp, registers->pc++);
            registers->pc = 0x0010;
            break;
        case 0xD8:  // RET C
            ret(registers->is_flag_set(FLAG_CARRY));
            break;
        case 0xD9:  // RETI
            interrupts->set_master_flag(true);
            registers->pc = mmu->read_short_stack(&registers->sp);
            break;
        case 0xDA:  // JP C, nn
            jump(registers->is_flag_set(FLAG_CARRY));
            break;
        case 0xDC:  // CALL C, nn
            call(registers->is_flag_set(FLAG_CARRY));
            break;
        case 0xDE:  // SUB n
            sbc(mmu->read_byte(registers->pc++));
            break;
        case 0xDF:  // RST $18
            mmu->write_short_stack(&registers->sp, registers->pc++);
            registers->pc = 0x0018;
            break;
        case 0xE0:  // LD ($FF00+n), A
            mmu->write_byte(0xff00 + mmu->read_byte(registers->pc++), registers->a);
            break;
        case 0xE1:  // POP HL
            registers->hl = mmu->read_short_stack(&registers->sp);
            break;
        case 0xE2:  // LD ($FF00+C), A
            mmu->write_byte(0xff00 + registers->c, registers->a);
            break;
        case 0xE5:  // PUSH HL
            mmu->write_short_stack(&registers->sp, registers->hl);
            break;
        case 0xE6:  // AND n
            and_(mmu->read_byte(registers->pc++));
            break;
        case 0xE7:  // RST $20
            mmu->write_short_stack(&registers->sp, registers->pc++);
            registers->pc = 0x0020;
            break;
        case 0xE8:  // ADD SP, n
            add(&registers->sp, (int8_t)mmu->read_byte(registers->pc++));
            break;
        case 0xE9:  // JP HL
            registers->pc = registers->hl;
            break;
        case 0xEA:  // LD (nn), A
            mmu->write_byte(mmu->read_short(registers->pc), registers->a);
            registers->pc += 2;
            break;
        case 0xEE:  // XOR n
            xor_(mmu->read_byte(registers->pc++));
            break;
        case 0xEF:  // RST $28
            mmu->write_short_stack(&registers->sp, registers->pc++);
            registers->pc = 0x0028;
            break;
        case 0xF0:  // LD A, ($FF00+n)
            registers->a = mmu->read_byte(0xff00 + mmu->read_byte(registers->pc++));
            break;
        case 0xF1:  // POP AF
            registers->af = mmu->read_short_stack(&registers->sp);
            registers->f &= 0xf0;  // Reset the 4 unused bits
            break;
        case 0xF2:  // LD A, (C)
            registers->a = mmu->read_byte(0xff00 + registers->c);
            break;
        case 0xF3:  // DI
            interrupts->set_master_flag(false);
            break;
        case 0xF5:  // PUSH AF
            mmu->write_short_stack(&registers->sp, registers->af);
            break;
        case 0xF6:  // OR n
            or_(mmu->read_byte(registers->pc++));
            break;
        case 0xF7:  // RST $30
            mmu->write_short_stack(&registers->sp, registers->pc++);
            registers->pc = 0x0030;
            break;
        case 0xF8:  // LDHL SP, n
            ldhl(mmu->read_byte(registers->pc++));
            break;
        case 0xF9:  // LD SP, HL
            registers->sp = registers->hl;
            break;
        case 0xFA:  // LD A, (nn)
            registers->a = mmu->read_byte(mmu->read_short(registers->pc));
            registers->pc += 2;
            break;
        case 0xFB:  // NI
            interrupts->set_master_flag(true);
            break;
        case 0xFE:  // CP n
            cp_n(mmu->read_byte(registers->pc++));
            break;
        case 0xFF:  // RST $38
            mmu->write_short_stack(&registers->sp, registers->pc++);
            registers->pc = 0x0038;
            break;
        default:
            std::cout << "FF40: " << +(mmu->read_byte(0xFF40)) << " FF41: " << +(mmu->read_byte(0xFF41))
                      << " FF42: " << +(mmu->read_byte(0xFF42)) << " FF44: " << +(mmu->read_byte(0xFF44)) << std::endl;
            registers->print_flags();
            registers->print_registers();
            printf("Unsupported opcode: 0x%02x at 0x%04x\n", opcode, this->registers->pc);
            printf("DIV: %d\n", mmu->timer.div);
            printf("Cycles: %d \n\n\n", mmu->clock.t);
            return;
            break;
    }
}

void InstructionSet::write_short_stack(uint16_t value) { mmu->write_short_stack(&registers->sp, value); }

uint16_t InstructionSet::read_short_stack() { return mmu->read_short_stack(&registers->sp); }

void InstructionSet::call(bool condition) {
    uint16_t operand = mmu->read_short(registers->pc);
    registers->pc += 2;

    mmu->clock.t_instr += 12;
    if (condition) {
        mmu->write_short_stack(&registers->sp, registers->pc);
        registers->pc = operand;
        mmu->clock.t_instr += 12;
    }
}

void InstructionSet::ret(bool condition) {
    if (condition) {
        registers->pc = mmu->read_short_stack(&registers->sp);
        mmu->clock.t_instr += 20;
    } else {
        mmu->clock.t_instr += 8;
    }
}

void InstructionSet::jump_add(bool condition) {
    if (condition) {
        registers->pc += 1 + (int8_t)(mmu->read_byte(registers->pc));
        mmu->clock.t_instr += 12;
    } else {
        registers->pc++;
        mmu->clock.t_instr += 8;
    }
}

void InstructionSet::jump(bool condition) {
    if (condition) {
        registers->pc = mmu->read_short(registers->pc);
        mmu->clock.t_instr += 16;
    } else {
        registers->pc += 2;
        mmu->clock.t_instr += 12;
    }
}
void InstructionSet::inc(uint8_t *value) {
    registers->set_flags(FLAG_HALF_CARRY, (*value & 0x0f) == 0x0f);

    *value += 1;

    registers->set_flags(FLAG_ZERO, !*value);
    registers->set_flags(FLAG_SUBTRACT, false);
}

void InstructionSet::dec(uint8_t *value) {
    registers->set_flags(FLAG_HALF_CARRY, !(*value & 0x0f));

    *value -= 1;

    registers->set_flags(FLAG_ZERO, !*value);
    registers->set_flags(FLAG_SUBTRACT, true);
}

void InstructionSet::cp(uint8_t value) {
    uint8_t temp_val = registers->a;
    registers->set_flags(FLAG_CARRY, value > temp_val);
    registers->set_flags(FLAG_HALF_CARRY, (value & 0x0f) > (temp_val & 0x0f));

    temp_val -= value;

    registers->set_flags(FLAG_ZERO, !temp_val);
    registers->set_flags(FLAG_SUBTRACT, true);
}

void InstructionSet::add(uint8_t *destination, uint8_t value) {
    uint16_t result = *destination + value;

    registers->set_flags(FLAG_CARRY, result > 0xff);
    registers->set_flags(FLAG_HALF_CARRY, ((*destination & 0x0f) + (value & 0x0f)) > 0x0f);

    *destination = result;

    registers->set_flags(FLAG_ZERO, !*destination);
    registers->set_flags(FLAG_SUBTRACT, false);
}

void InstructionSet::add(uint16_t *destination, uint16_t value) {
    uint32_t result = *destination + value;

    registers->set_flags(FLAG_CARRY, result > 0xffff);
    registers->set_flags(FLAG_HALF_CARRY, ((*destination & 0x0fff) + (value & 0x0fff)) > 0x0fff);

    *destination = (uint16_t)result;

    registers->set_flags(FLAG_SUBTRACT, false);
}

void InstructionSet::add(uint16_t *destination, int8_t value) {
    uint16_t result = *destination + value;

    registers->set_flags(FLAG_CARRY, ((registers->sp ^ value ^ (result & 0xFFFF)) & 0x100) == 0x100);
    registers->set_flags(FLAG_HALF_CARRY, ((registers->sp ^ value ^ (result & 0xFFFF)) & 0x10) == 0x10);

    *destination = result & 0xFFFF;

    registers->set_flags(FLAG_SUBTRACT | FLAG_ZERO, false);
}
void InstructionSet::ldhl(int8_t value) {
    uint16_t result = registers->sp + value;

    registers->set_flags(FLAG_CARRY, ((registers->sp ^ value ^ result) & 0x100) == 0x100);
    registers->set_flags(FLAG_HALF_CARRY, ((registers->sp ^ value ^ result) & 0x10) == 0x10);

    registers->hl = result;

    registers->set_flags(FLAG_SUBTRACT | FLAG_ZERO, false);
}

void InstructionSet::adc(uint8_t value) {
    int carry = registers->is_flag_set(FLAG_CARRY) ? 1 : 0;
    int result = registers->a + value + carry;

    registers->set_flags(FLAG_ZERO, !(int8_t)result);
    registers->set_flags(FLAG_CARRY, result > 0xff);
    registers->set_flags(FLAG_HALF_CARRY, ((registers->a & 0x0F) + (value & 0x0f) + carry) > 0x0F);
    registers->set_flags(FLAG_SUBTRACT, false);

    registers->a = (int8_t)(result & 0xff);
}

void InstructionSet::and_(uint8_t value) {
    registers->a = registers->a & value;

    registers->set_flags(FLAG_ZERO, !registers->a);
    registers->set_flags(FLAG_HALF_CARRY, true);
    registers->set_flags(FLAG_SUBTRACT | FLAG_CARRY, false);
}

void InstructionSet::or_(uint8_t value) {
    registers->a |= value;

    registers->set_flags(FLAG_ZERO, !registers->a);
    registers->set_flags(FLAG_CARRY | FLAG_SUBTRACT | FLAG_HALF_CARRY, false);
}

void InstructionSet::sub(uint8_t value) {
    registers->set_flags(FLAG_CARRY, value > registers->a);
    registers->set_flags(FLAG_HALF_CARRY, (value & 0x0f) > (registers->a & 0x0f));

    registers->a -= value;

    registers->set_flags(FLAG_ZERO, !registers->a);
    registers->set_flags(FLAG_SUBTRACT, true);
}

void InstructionSet::sbc(uint8_t value) {
    bool is_carry = registers->is_flag_set(FLAG_CARRY);

    registers->set_flags(FLAG_CARRY, (value + is_carry) > registers->a);
    registers->set_flags(FLAG_HALF_CARRY, ((value & 0x0f) + is_carry) > (registers->a & 0x0f));

    registers->a -= (value + is_carry);

    registers->set_flags(FLAG_ZERO, !registers->a);
    registers->set_flags(FLAG_SUBTRACT, true);
}
void InstructionSet::xor_(uint8_t value) {
    registers->a ^= value;

    registers->set_flags(FLAG_ZERO, !registers->a);
    registers->set_flags(FLAG_CARRY | FLAG_SUBTRACT | FLAG_HALF_CARRY, false);
}

void InstructionSet::cp_n(uint8_t operand) {
    registers->set_flags(FLAG_SUBTRACT, true);
    registers->set_flags(FLAG_ZERO, registers->a == operand);
    registers->set_flags(FLAG_CARRY, operand > registers->a);
    registers->set_flags(FLAG_HALF_CARRY, (operand & 0x0f) > (registers->a & 0x0f));
}
















//gb.cpp
void GB::init(std::string rom, bool no_bootrom, std::string bootrom, std::string save_file, bool debug, bool sound) {
    Cartridge *cartridge = new Cartridge(rom, save_file);
    this->init(cartridge, no_bootrom, bootrom, debug, sound);
}

void GB::init(Cartridge *cartridge, bool no_bootrom, std::string bootrom, bool debug, bool sound) {
    this->cartridge = cartridge;
    mmu = new MMU(cartridge);

    interrupts = new Interrupts(&registers, mmu);
    cpu = new CPU(&registers, interrupts, mmu);
    ppu = new PPU(&registers, interrupts, mmu);
    timer = new Timer(mmu, interrupts);
    joypad = new Joypad(&status, interrupts, mmu);
    status.debug = debug;

    if (no_bootrom)
        cpu->no_bootrom_init();
    else if (!bootrom.empty())
        mmu->load_boot_rom(bootrom);
    else
        mmu->load_default_boot_rom();

    if (sound)
        apu = new APU(&status, mmu);

    if (debug)
        renderer = new DebugRenderer(&status, cpu, ppu, &registers, interrupts, mmu);
    else
        renderer = new Renderer(&status, cpu, ppu, &registers, interrupts, mmu);
    renderer->init();

    status.isRunning = true;
}

bool GB::run_step() {
    if (!status.isPaused || status.doStep) {
        mmu->clock.t_instr = 0;
        bool interrupted = interrupts->check();
        if (!interrupted)
            cpu->step();

        timer->inc();
        ppu->step();
    }

    status.doStep = false;
    joypad->check(mmu->clock.t_instr);

    if (ppu->can_render || status.isPaused) {
        renderer->render();
        ppu->can_render = false;
        return true;
    }
    return false;
}

void GB::run() {
    while (status.isRunning) {
        this->run_step();
    }
}

void GB::run_until_next_frame() {
    while (!this->run_step()) {
    }
}













//ext_instructions.cpp
void InstructionSet::extended_execute(uint8_t opcode) {
    mmu->clock.t_instr += extendedInstructionTicks[opcode];

    switch (opcode) {
        case 0x00:  // RLC B
            rlc(&registers->b);
            break;
        case 0x01:  // RLC C
            rlc(&registers->c);
            break;
        case 0x02:  // RLC D
            rlc(&registers->d);
            break;
        case 0x03:  // RLC E
            rlc(&registers->e);
            break;
        case 0x04:  // RLC H
            rlc(&registers->h);
            break;
        case 0x05:  // RLC L
            rlc(&registers->l);
            break;
        case 0x06:  // RLC (HL)
        {
            uint8_t value = mmu->read_byte(registers->hl);
            rlc(&value);
            mmu->write_byte(registers->hl, value);
            break;
        }
        case 0x07:  // RLC A
            rlc(&registers->a);
            break;
        case 0x08:  // RRC B
            rrc(&registers->b);
            break;
        case 0x09:  // RRC C
            rrc(&registers->c);
            break;
        case 0x0A:  // RRC D
            rrc(&registers->d);
            break;
        case 0x0B:  // RRC E
            rrc(&registers->e);
            break;
        case 0x0C:  // RRC H
            rrc(&registers->h);
            break;
        case 0x0D:  // RRC L
            rrc(&registers->l);
            break;
        case 0x0E:  // RRC (HL)
        {
            uint8_t value = mmu->read_byte(registers->hl);
            rrc(&value);
            mmu->write_byte(registers->hl, value);
            break;
        }
        case 0x0F:  // RRC A
            rrc(&registers->a);
            break;
        case 0x10:  // RL B
            rl(&registers->b);
            break;
        case 0x11:  // RL C
            rl(&registers->c);
            break;
        case 0x12:  // RL D
            rl(&registers->d);
            break;
        case 0x13:  // RL E
            rl(&registers->e);
            break;
        case 0x14:  // RL H
            rl(&registers->h);
            break;
        case 0x15:  // RL L
            rl(&registers->l);
            break;
        case 0x16:  // RL (HL)
        {
            uint8_t value = mmu->read_byte(registers->hl);
            rl(&value);
            mmu->write_byte(registers->hl, value);
            break;
        }
        case 0x17:  // RL A
            rl(&registers->a);
            break;
        case 0x18:  // RR B
            rr(&registers->b);
            break;
        case 0x19:  // RR C
            rr(&registers->c);
            break;
        case 0x1A:  // RR D
            rr(&registers->d);
            break;
        case 0x1B:  // RR E
            rr(&registers->e);
            break;
        case 0x1C:  // RR H
            rr(&registers->h);
            break;
        case 0x1D:  // RR L
            rr(&registers->l);
            break;
        case 0x1E:  // RR (HL)
        {
            uint8_t value = mmu->read_byte(registers->hl);
            rr(&value);
            mmu->write_byte(registers->hl, value);
            break;
        }
        case 0x1F:  // RR A
            rr(&registers->a);
            break;
        case 0x20:  // SLA B
            sla(&registers->b);
            break;
        case 0x21:  // SLA C
            sla(&registers->c);
            break;
        case 0x22:  // SLA D
            sla(&registers->d);
            break;
        case 0x23:  // SLA E
            sla(&registers->e);
            break;
        case 0x24:  // SLA H
            sla(&registers->h);
            break;
        case 0x25:  // SLA L
            sla(&registers->l);
            break;
        case 0x26:  // SLA (HL)
        {
            uint8_t value = mmu->read_byte(registers->hl);
            sla(&value);
            mmu->write_byte(registers->hl, value);
            break;
        }
        case 0x27:  // SRA A
            sla(&registers->a);
            break;
        case 0x28:  // SRA B
            sra(&registers->b);
            break;
        case 0x29:  // SRA C
            sra(&registers->c);
            break;
        case 0x2A:  // SRA D
            sra(&registers->d);
            break;
        case 0x2B:  // SRA E
            sra(&registers->e);
            break;
        case 0x2C:  // SRA H
            sra(&registers->h);
            break;
        case 0x2D:  // SRA L
            sra(&registers->l);
            break;
        case 0x2E:  // SRA (HL)
        {
            uint8_t value = mmu->read_byte(registers->hl);
            sra(&value);
            mmu->write_byte(registers->hl, value);
            break;
        }
        case 0x2F:  // SRA A
            sra(&registers->a);
            break;
        case 0x30:  // SWAP B
            swap(&registers->b);
            break;
        case 0x31:  // SWAP C
            swap(&registers->c);
            break;
        case 0x32:  // SWAP D
            swap(&registers->d);
            break;
        case 0x33:  // SWAP E
            swap(&registers->e);
            break;
        case 0x34:  // SWAP H
            swap(&registers->h);
            break;
        case 0x35:  // SWAP L
            swap(&registers->l);
            break;
        case 0x36:  // SWAP (HL)
        {
            uint8_t value = mmu->read_byte(registers->hl);
            swap(&value);
            mmu->write_byte(registers->hl, value);
            break;
        }
        case 0x37:  // SWAP A
            swap(&registers->a);
            break;
        case 0x38:  // SRL B
            srl(&registers->b);
            break;
        case 0x39:  // SRL C
            srl(&registers->c);
            break;
        case 0x3A:  // SRL D
            srl(&registers->d);
            break;
        case 0x3B:  // SRL E
            srl(&registers->e);
            break;
        case 0x3C:  // SRL H
            srl(&registers->h);
            break;
        case 0x3D:  // SRL L
            srl(&registers->l);
            break;
        case 0x3E:  // SRL (HL)
        {
            uint8_t value = mmu->read_byte(registers->hl);
            srl(&value);
            mmu->write_byte(registers->hl, value);
            break;
        }
        case 0x3F:  // SRL A
            srl(&registers->a);
            break;
        case 0x40:  // BIT 0, B
            bit(1 << 0, registers->b);
            break;
        case 0x41:  // BIT 0, C
            bit(1 << 0, registers->c);
            break;
        case 0x42:  // BIT 0, D
            bit(1 << 0, registers->d);
            break;
        case 0x43:  // BIT 0, E
            bit(1 << 0, registers->e);
            break;
        case 0x44:  // BIT 0, H
            bit(1 << 0, registers->h);
            break;
        case 0x45:  // BIT 0, L
            bit(1 << 0, registers->l);
            break;
        case 0x46:  // BIT 0, (HL)
        {
            uint8_t value = mmu->read_byte(registers->hl);
            bit(1 << 0, value);
            mmu->write_byte(registers->hl, value);
            break;
        }
        case 0x47:  // BIT 0, A
            bit(1 << 0, registers->a);
            break;

        case 0x48:  // BIT 1, B
            bit(1 << 1, registers->b);
            break;
        case 0x49:  // BIT 1, C
            bit(1 << 1, registers->c);
            break;
        case 0x4A:  // BIT 1, D
            bit(1 << 1, registers->d);
            break;
        case 0x4B:  // BIT 1, E
            bit(1 << 1, registers->e);
            break;
        case 0x4C:  // BIT 1, H
            bit(1 << 1, registers->h);
            break;
        case 0x4D:  // BIT 1, L
            bit(1 << 1, registers->l);
            break;
        case 0x4E:  // BIT 1, (HL)
        {
            uint8_t value = mmu->read_byte(registers->hl);
            bit(1 << 1, value);
            mmu->write_byte(registers->hl, value);
            break;
        }
        case 0x4F:  // BIT 1, A
            bit(1 << 1, registers->a);
            break;
        case 0x50:  // BIT 2, B
            bit(1 << 2, registers->b);
            break;
        case 0x51:  // BIT 2, C
            bit(1 << 2, registers->c);
            break;
        case 0x52:  // BIT 2, D
            bit(1 << 2, registers->d);
            break;
        case 0x53:  // BIT 2, E
            bit(1 << 2, registers->e);
            break;
        case 0x54:  // BIT 2, H
            bit(1 << 2, registers->h);
            break;
        case 0x55:  // BIT 2, L
            bit(1 << 2, registers->l);
            break;
        case 0x56:  // BIT 2, (HL)
        {
            uint8_t value = mmu->read_byte(registers->hl);
            bit(1 << 2, value);
            mmu->write_byte(registers->hl, value);
            break;
        }
        case 0x57:  // BIT 2, A
            bit(1 << 2, registers->a);
            break;
        case 0x58:  // BIT 3, B
            bit(1 << 3, registers->b);
            break;
        case 0x59:  // BIT 3, C
            bit(1 << 3, registers->c);
            break;
        case 0x5A:  // BIT 3, D
            bit(1 << 3, registers->d);
            break;
        case 0x5B:  // BIT 3, E
            bit(1 << 3, registers->e);
            break;
        case 0x5C:  // BIT 3, H
            bit(1 << 3, registers->h);
            break;
        case 0x5D:  // BIT 3, L
            bit(1 << 3, registers->l);
            break;
        case 0x5E:  // BIT 3, (HL)
        {
            uint8_t value = mmu->read_byte(registers->hl);
            bit(1 << 3, value);
            mmu->write_byte(registers->hl, value);
            break;
        }
        case 0x5F:  // BIT 3, A
            bit(1 << 3, registers->a);
            break;
        case 0x60:  // BIT 4, B
            bit(1 << 4, registers->b);
            break;
        case 0x61:  // BIT 4, C
            bit(1 << 4, registers->c);
            break;
        case 0x62:  // BIT 4, D
            bit(1 << 4, registers->d);
            break;
        case 0x63:  // BIT 4, E
            bit(1 << 4, registers->e);
            break;
        case 0x64:  // BIT 4, H
            bit(1 << 4, registers->h);
            break;
        case 0x65:  // BIT 4, L
            bit(1 << 4, registers->l);
            break;
        case 0x66:  // BIT 4, (HL)
        {
            uint8_t value = mmu->read_byte(registers->hl);
            bit(1 << 4, value);
            mmu->write_byte(registers->hl, value);
            break;
        }
        case 0x67:  // BIT 4, A
            bit(1 << 4, registers->a);
            break;
        case 0x68:  // BIT 5, B
            bit(1 << 5, registers->b);
            break;
        case 0x69:  // BIT 5, C
            bit(1 << 5, registers->c);
            break;
        case 0x6A:  // BIT 5, D
            bit(1 << 5, registers->d);
            break;
        case 0x6B:  // BIT 5, E
            bit(1 << 5, registers->e);
            break;
        case 0x6C:  // BIT 5, H
            bit(1 << 5, registers->h);
            break;
        case 0x6D:  // BIT 5, L
            bit(1 << 5, registers->l);
            break;
        case 0x6E:  // BIT 5, (HL)
        {
            uint8_t value = mmu->read_byte(registers->hl);
            bit(1 << 5, value);
            mmu->write_byte(registers->hl, value);
            break;
        }
        case 0x6F:  // BIT 5, A
            bit(1 << 5, registers->a);
            break;
        case 0x70:  // BIT 6, B
            bit(1 << 6, registers->b);
            break;
        case 0x71:  // BIT 6, C
            bit(1 << 6, registers->c);
            break;
        case 0x72:  // BIT 6, D
            bit(1 << 6, registers->d);
            break;
        case 0x73:  // BIT 6, E
            bit(1 << 6, registers->e);
            break;
        case 0x74:  // BIT 6, H
            bit(1 << 6, registers->h);
            break;
        case 0x75:  // BIT 6, L
            bit(1 << 6, registers->l);
            break;
        case 0x76:  // BIT 6, (HL)
        {
            uint8_t value = mmu->read_byte(registers->hl);
            bit(1 << 6, value);
            mmu->write_byte(registers->hl, value);
            break;
        }
        case 0x77:  // BIT 6, A
            bit(1 << 6, registers->a);
            break;
        case 0x78:  // BIT 7, B
            bit(1 << 7, registers->b);
            break;
        case 0x79:  // BIT 7, C
            bit(1 << 7, registers->c);
            break;
        case 0x7A:  // BIT 7, D
            bit(1 << 7, registers->d);
            break;
        case 0x7B:  // BIT 7, E
            bit(1 << 7, registers->e);
            break;
        case 0x7C:  // BIT 7, H
            bit(1 << 7, registers->h);
            break;
        case 0x7D:  // BIT 7, L
            bit(1 << 7, registers->l);
            break;
        case 0x7E:  // BIT 7, (HL)
        {
            uint8_t value = mmu->read_byte(registers->hl);
            bit(1 << 7, value);
            mmu->write_byte(registers->hl, value);
            break;
        }
        case 0x7F:  // BIT 7, A
            bit(1 << 7, registers->a);
            break;
        case 0x80:  // RES 0, B
            res(1 << 0, &registers->b);
            break;
        case 0x81:  // RES 0, C
            res(1 << 0, &registers->c);
            break;
        case 0x82:  // RES 0, D
            res(1 << 0, &registers->d);
            break;
        case 0x83:  // RES 0, E
            res(1 << 0, &registers->e);
            break;
        case 0x84:  // RES 0, H
            res(1 << 0, &registers->h);
            break;
        case 0x85:  // RES 0, L
            res(1 << 0, &registers->l);
            break;
        case 0x86:  // RES 0, (HL)
        {
            uint8_t value = mmu->read_byte(registers->hl);
            res(1 << 0, &value);
            mmu->write_byte(registers->hl, value);
            break;
        }
        case 0x87:  // RES 0, A
            res(1 << 0, &registers->a);
            break;

        case 0x88:  // RES 1, B
            res(1 << 1, &registers->b);
            break;
        case 0x89:  // RES 1, C
            res(1 << 1, &registers->c);
            break;
        case 0x8A:  // RES 1, D
            res(1 << 1, &registers->d);
            break;
        case 0x8B:  // RES 1, E
            res(1 << 1, &registers->e);
            break;
        case 0x8C:  // RES 1, H
            res(1 << 1, &registers->h);
            break;
        case 0x8D:  // RES 1, L
            res(1 << 1, &registers->l);
            break;
        case 0x8E:  // RES 1, (HL)
        {
            uint8_t value = mmu->read_byte(registers->hl);
            res(1 << 1, &value);
            mmu->write_byte(registers->hl, value);
            break;
        }
        case 0x8F:  // RES 1, A
            res(1 << 1, &registers->a);
            break;
        case 0x90:  // RES 2, B
            res(1 << 2, &registers->b);
            break;
        case 0x91:  // RES 2, C
            res(1 << 2, &registers->c);
            break;
        case 0x92:  // RES 2, D
            res(1 << 2, &registers->d);
            break;
        case 0x93:  // RES 2, E
            res(1 << 2, &registers->e);
            break;
        case 0x94:  // RES 2, H
            res(1 << 2, &registers->h);
            break;
        case 0x95:  // RES 2, L
            res(1 << 2, &registers->l);
            break;
        case 0x96:  // RES 2, (HL)
        {
            uint8_t value = mmu->read_byte(registers->hl);
            res(1 << 2, &value);
            mmu->write_byte(registers->hl, value);
            break;
        }
        case 0x97:  // RES 2, A
            res(1 << 2, &registers->a);
            break;
        case 0x98:  // RES 3, B
            res(1 << 3, &registers->b);
            break;
        case 0x99:  // RES 3, C
            res(1 << 3, &registers->c);
            break;
        case 0x9A:  // RES 3, D
            res(1 << 3, &registers->d);
            break;
        case 0x9B:  // RES 3, E
            res(1 << 3, &registers->e);
            break;
        case 0x9C:  // RES 3, H
            res(1 << 3, &registers->h);
            break;
        case 0x9D:  // RES 3, L
            res(1 << 3, &registers->l);
            break;
        case 0x9E:  // RES 3, (HL)
        {
            uint8_t value = mmu->read_byte(registers->hl);
            res(1 << 3, &value);
            mmu->write_byte(registers->hl, value);
            break;
        }
        case 0x9F:  // RES 3, A
            res(1 << 3, &registers->a);
            break;
        case 0xA0:  // RES 4, B
            res(1 << 4, &registers->b);
            break;
        case 0xA1:  // RES 4, C
            res(1 << 4, &registers->c);
            break;
        case 0xA2:  // RES 4, D
            res(1 << 4, &registers->d);
            break;
        case 0xA3:  // RES 4, E
            res(1 << 4, &registers->e);
            break;
        case 0xA4:  // RES 4, H
            res(1 << 4, &registers->h);
            break;
        case 0xA5:  // RES 4, L
            res(1 << 4, &registers->l);
            break;
        case 0xA6:  // RES 4, (HL)
        {
            uint8_t value = mmu->read_byte(registers->hl);
            res(1 << 4, &value);
            mmu->write_byte(registers->hl, value);
            break;
        }
        case 0xa7:  // RES 4, A
            res(1 << 4, &registers->a);
            break;
        case 0xa8:  // RES 5, B
            res(1 << 5, &registers->b);
            break;
        case 0xa9:  // RES 5, C
            res(1 << 5, &registers->c);
            break;
        case 0xAA:  // RES 5, D
            res(1 << 5, &registers->d);
            break;
        case 0xAB:  // RES 5, E
            res(1 << 5, &registers->e);
            break;
        case 0xAC:  // RES 5, H
            res(1 << 5, &registers->h);
            break;
        case 0xAD:  // RES 5, L
            res(1 << 5, &registers->l);
            break;
        case 0xAE:  // RES 5, (HL)
        {
            uint8_t value = mmu->read_byte(registers->hl);
            res(1 << 5, &value);
            mmu->write_byte(registers->hl, value);
            break;
        }
        case 0xAF:  // RES 5, A
            res(1 << 5, &registers->a);
            break;
        case 0xB0:  // RES 6, B
            res(1 << 6, &registers->b);
            break;
        case 0xB1:  // RES 6, C
            res(1 << 6, &registers->c);
            break;
        case 0xB2:  // RES 6, D
            res(1 << 6, &registers->d);
            break;
        case 0xB3:  // RES 6, E
            res(1 << 6, &registers->e);
            break;
        case 0xB4:  // RES 6, H
            res(1 << 6, &registers->h);
            break;
        case 0xB5:  // RES 6, L
            res(1 << 6, &registers->l);
            break;
        case 0xB6:  // RES 6, (HL)
        {
            uint8_t value = mmu->read_byte(registers->hl);
            res(1 << 6, &value);
            mmu->write_byte(registers->hl, value);
            break;
        }
        case 0xb7:  // RES 6, A
            res(1 << 6, &registers->a);
            break;
        case 0xb8:  // RES 7, B
            res(1 << 7, &registers->b);
            break;
        case 0xb9:  // RES 7, C
            res(1 << 7, &registers->c);
            break;
        case 0xBA:  // RES 7, D
            res(1 << 7, &registers->d);
            break;
        case 0xBB:  // RES 7, E
            res(1 << 7, &registers->e);
            break;
        case 0xBC:  // RES 7, H
            res(1 << 7, &registers->h);
            break;
        case 0xBD:  // RES 7, L
            res(1 << 7, &registers->l);
            break;
        case 0xBE:  // RES 7, (HL)
        {
            uint8_t value = mmu->read_byte(registers->hl);
            res(1 << 7, &value);
            mmu->write_byte(registers->hl, value);
            break;
        }
        case 0xBF:  // RES 7, A
            res(1 << 7, &registers->a);
            break;
        case 0xC0:  // SET 0, B
            set(1 << 0, &registers->b);
            break;
        case 0xC1:  // SET 0, C
            set(1 << 0, &registers->c);
            break;
        case 0xC2:  // SET 0, D
            set(1 << 0, &registers->d);
            break;
        case 0xC3:  // SET 0, E
            set(1 << 0, &registers->e);
            break;
        case 0xC4:  // SET 0, H
            set(1 << 0, &registers->h);
            break;
        case 0xC5:  // SET 0, L
            set(1 << 0, &registers->l);
            break;
        case 0xC6:  // SET 0, (HL)
        {
            uint8_t value = mmu->read_byte(registers->hl);
            set(1 << 0, &value);
            mmu->write_byte(registers->hl, value);
            break;
        }
        case 0xc7:  // SET 0, A
            set(1 << 0, &registers->a);
            break;
        case 0xc8:  // SET 1, B
            set(1 << 1, &registers->b);
            break;
        case 0xc9:  // SET 1, C
            set(1 << 1, &registers->c);
            break;
        case 0xCA:  // SET 1, D
            set(1 << 1, &registers->d);
            break;
        case 0xCB:  // SET 1, E
            set(1 << 1, &registers->e);
            break;
        case 0xCC:  // SET 1, H
            set(1 << 1, &registers->h);
            break;
        case 0xCD:  // SET 1, L
            set(1 << 1, &registers->l);
            break;
        case 0xCE:  // SET 1, (HL)
        {
            uint8_t value = mmu->read_byte(registers->hl);
            set(1 << 1, &value);
            mmu->write_byte(registers->hl, value);
            break;
        }
        case 0xCF:  // SET 1, A
            set(1 << 1, &registers->a);
            break;
        case 0xD0:  // SET 2, B
            set(1 << 2, &registers->b);
            break;
        case 0xD1:  // SET 2, C
            set(1 << 2, &registers->c);
            break;
        case 0xD2:  // SET 2, D
            set(1 << 2, &registers->d);
            break;
        case 0xD3:  // SET 2, E
            set(1 << 2, &registers->e);
            break;
        case 0xD4:  // SET 2, H
            set(1 << 2, &registers->h);
            break;
        case 0xD5:  // SET 2, L
            set(1 << 2, &registers->l);
            break;
        case 0xD6:  // SET 2, (HL)
        {
            uint8_t value = mmu->read_byte(registers->hl);
            set(1 << 2, &value);
            mmu->write_byte(registers->hl, value);
            break;
        }
        case 0xD7:  // SET 2, A
            set(1 << 2, &registers->a);
            break;
        case 0xD8:  // SET 3, B
            set(1 << 3, &registers->b);
            break;
        case 0xD9:  // SET 3, C
            set(1 << 3, &registers->c);
            break;
        case 0xDA:  // SET 3, D
            set(1 << 3, &registers->d);
            break;
        case 0xDB:  // SET 3, E
            set(1 << 3, &registers->e);
            break;
        case 0xDC:  // SET 3, H
            set(1 << 3, &registers->h);
            break;
        case 0xDD:  // SET 3, L
            set(1 << 3, &registers->l);
            break;
        case 0xDE:  // SET 3, (HL)
        {
            uint8_t value = mmu->read_byte(registers->hl);
            set(1 << 3, &value);
            mmu->write_byte(registers->hl, value);
            break;
        }
        case 0xDF:  // SET 3, A
            set(1 << 3, &registers->a);
            break;
        case 0xE0:  // SET 4, B
            set(1 << 4, &registers->b);
            break;
        case 0xE1:  // SET 4, C
            set(1 << 4, &registers->c);
            break;
        case 0xE2:  // SET 4, D
            set(1 << 4, &registers->d);
            break;
        case 0xE3:  // SET 4, E
            set(1 << 4, &registers->e);
            break;
        case 0xE4:  // SET 4, H
            set(1 << 4, &registers->h);
            break;
        case 0xE5:  // SET 4, L
            set(1 << 4, &registers->l);
            break;
        case 0xE6:  // SET 4, (HL)
        {
            uint8_t value = mmu->read_byte(registers->hl);
            set(1 << 4, &value);
            mmu->write_byte(registers->hl, value);
            break;
        }
        case 0xE7:  // SET 4, A
            set(1 << 4, &registers->a);
            break;
        case 0xE8:  // SET 5, B
            set(1 << 5, &registers->b);
            break;
        case 0xE9:  // SET 5, C
            set(1 << 5, &registers->c);
            break;
        case 0xEA:  // SET 5, D
            set(1 << 5, &registers->d);
            break;
        case 0xEB:  // SET 5, E
            set(1 << 5, &registers->e);
            break;
        case 0xEC:  // SET 5, H
            set(1 << 5, &registers->h);
            break;
        case 0xED:  // SET 5, L
            set(1 << 5, &registers->l);
            break;
        case 0xEE:  // SET 5, (HL)
        {
            uint8_t value = mmu->read_byte(registers->hl);
            set(1 << 5, &value);
            mmu->write_byte(registers->hl, value);
            break;
        }
        case 0xEF:  // SET 5, A
            set(1 << 5, &registers->a);
            break;
        case 0xF0:  // SET 6, B
            set(1 << 6, &registers->b);
            break;
        case 0xF1:  // SET 6, C
            set(1 << 6, &registers->c);
            break;
        case 0xF2:  // SET 6, D
            set(1 << 6, &registers->d);
            break;
        case 0xF3:  // SET 6, E
            set(1 << 6, &registers->e);
            break;
        case 0xF4:  // SET 6, H
            set(1 << 6, &registers->h);
            break;
        case 0xF5:  // SET 6, L
            set(1 << 6, &registers->l);
            break;
        case 0xF6:  // SET 6, (HL)
        {
            uint8_t value = mmu->read_byte(registers->hl);
            set(1 << 6, &value);
            mmu->write_byte(registers->hl, value);
            break;
        }
        case 0xF7:  // SET 6, A
            set(1 << 6, &registers->a);
            break;
        case 0xF8:  // SET 7, B
            set(1 << 7, &registers->b);
            break;
        case 0xF9:  // SET 7, C
            set(1 << 7, &registers->c);
            break;
        case 0xFA:  // SET 7, D
            set(1 << 7, &registers->d);
            break;
        case 0xFB:  // SET 7, E
            set(1 << 7, &registers->e);
            break;
        case 0xFC:  // SET 7, H
            set(1 << 7, &registers->h);
            break;
        case 0xFD:  // SET 7, L
            set(1 << 7, &registers->l);
            break;
        case 0xFE:  // SET 7, (HL)
        {
            uint8_t value = mmu->read_byte(registers->hl);
            set(1 << 7, &value);
            mmu->write_byte(registers->hl, value);
            break;
        }
        case 0xFF:  // SET 7, A
            set(1 << 7, &registers->a);
            break;
        default:
            printf("Unsupported CB opcode: 0x%02x at 0x%04x\n\n\n", opcode, this->registers->pc);
            return;
            break;
    }
}

void InstructionSet::bit(uint8_t bit, uint8_t value) {
    registers->set_flags(FLAG_ZERO, !(value & bit));
    registers->set_flags(FLAG_HALF_CARRY, true);
    registers->set_flags(FLAG_SUBTRACT, false);
}

void InstructionSet::res(uint8_t bit, uint8_t *rgst) { *rgst &= ~(bit); }

void InstructionSet::set(uint8_t bit, uint8_t *rgst) { *rgst |= bit; }

void InstructionSet::rl(uint8_t *value) {
    int carry = registers->is_flag_set(FLAG_CARRY);

    registers->set_flags(FLAG_CARRY, *value & (1 << 7));

    *value <<= 1;
    *value += carry;

    registers->set_flags(FLAG_ZERO, !*value);
    registers->set_flags(FLAG_SUBTRACT | FLAG_HALF_CARRY, false);
}

void InstructionSet::rlc(uint8_t *value) {
    int carry = (*value >> 7) & 0x01;

    registers->set_flags(FLAG_CARRY, *value & (1 << 7));

    *value <<= 1;
    *value += carry;

    registers->set_flags(FLAG_ZERO, !*value);
    registers->set_flags(FLAG_SUBTRACT | FLAG_HALF_CARRY, false);
}

void InstructionSet::rr(uint8_t *value) {
    int carry = registers->is_flag_set(FLAG_CARRY);

    registers->set_flags(FLAG_CARRY, *value & 0x01);

    *value >>= 1;
    *value |= (carry << 7);

    registers->set_flags(FLAG_ZERO, !*value);
    registers->set_flags(FLAG_SUBTRACT | FLAG_HALF_CARRY, false);
}

void InstructionSet::rrc(uint8_t *value) {
    int carry = *value & 0x01;

    registers->set_flags(FLAG_CARRY, carry);

    *value >>= 1;
    *value |= (carry << 7);

    registers->set_flags(FLAG_ZERO, !*value);
    registers->set_flags(FLAG_SUBTRACT | FLAG_HALF_CARRY, false);
}

// Shift n left into Carry
void InstructionSet::sla(uint8_t *value) {
    registers->set_flags(FLAG_CARRY, *value & (1 << 7));

    *value <<= 1;

    registers->set_flags(FLAG_ZERO, !*value);
    registers->set_flags(FLAG_SUBTRACT | FLAG_HALF_CARRY, false);
}

// Shift n right into Carry. Don't change MSB
void InstructionSet::sra(uint8_t *value) {
    registers->set_flags(FLAG_CARRY, *value & 0x01);

    int msb = *value & (1 << 7);
    *value >>= 1;
    *value |= msb;

    registers->set_flags(FLAG_ZERO, !*value);
    registers->set_flags(FLAG_SUBTRACT | FLAG_HALF_CARRY, false);
}

// Shift n right into Carry. Reset MSB
void InstructionSet::srl(uint8_t *value) {
    registers->set_flags(FLAG_CARRY, *value & 0x01);

    *value >>= 1;

    registers->set_flags(FLAG_ZERO, !*value);
    registers->set_flags(FLAG_SUBTRACT | FLAG_HALF_CARRY, false);
}

// Swap lower and upper nibbles
void InstructionSet::swap(uint8_t *value) {
    uint8_t lower = *value << 4;
    *value = (*value >> 4) | lower;

    registers->set_flags(FLAG_ZERO, !*value);
    registers->set_flags(FLAG_SUBTRACT | FLAG_HALF_CARRY | FLAG_CARRY, false);
}




























//debug renderer.cpp
using uint = unsigned int; // ahora 'uint' existe
void DebugRenderer::init() {
    viewport_pixels.fill(0xFF);
    tilemap_pixels.fill(0xFF);
    spritemap_pixels.fill(0xFF);
    background_pixels.fill(0xFF);

    init_window(window_width, window_height);

    // Initialize SDL_ttf
    if (!TTF_Init()) {
        fprintf(stderr, "Couldn't initialize TTF: %s\n", SDL_GetError());
        SDL_Quit();
    }

    font = TTF_OpenFont("fonts/VT323-Regular.ttf", 18);

    this->viewport_texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING,
                                               this->viewport_width, this->viewport_height);
    this->background_texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING,
                                                 this->background_width, this->background_height);
    this->spritemap_texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING,
                                                this->spritemap_width, this->spritemap_height);
    this->tilemap_texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING,
                                              this->tilemap_width, this->tilemap_height);
}

void DebugRenderer::draw() {
    draw_viewport();
    draw_background();
    draw_tilemap();
    draw_spritemap();

    SDL_RenderTexture(renderer, background_texture, NULL, &background_rect);
    SDL_RenderTexture(renderer, tilemap_texture, NULL, &tilemap_rect);
    SDL_RenderTexture(renderer, spritemap_texture, NULL, &spritemap_rect);

    draw_background_overflow();
    draw_status();
}

std::string to_hex_string(const uint i) {
    std::stringstream s;
    s << "0x" << std::setfill('0') << std::setw(2) << std::uppercase << std::hex << i;
    return s.str();
}

void DebugRenderer::draw_background() {
    for (int i = 0; i <= 1023; i++) {
        int tile = mmu->read_byte(0x9800 + i);
        if (!this->ppu->control->bgWindowDataSelect && tile < 128)
            tile += 256;

        for (int y = 0; y < 8; y++) {
            for (int x = 0; x < 8; x++) {
                uint8_t color = mmu->tiles[tile].pixels[y][x];
                int xi = (i % 32) * 8 + x;
                int yi = (i / 32) * 8 + y;
                int offset = 4 * (yi * background_width + xi);
                Colour colour = mmu->palette_BGP[color];
                std::copy(colour.colours, colour.colours + 4, background_pixels.begin() + offset);
            }
        }
    }

    // Draw sprites
    for (auto sprite : mmu->sprites) {
        if (!sprite.ready)
            continue;
        for (int tile_num = 0; tile_num < 1 + int(ppu->control->spriteSize); tile_num++) {
            int y_pos = sprite.y + tile_num * 8;
            // Iterate over both tiles
            for (int x = 0; x < 8; x++) {
                for (int y = 0; y < 8; y++) {
                    uint8_t xF = sprite.options.xFlip ? 7 - x : x;
                    uint8_t yF = sprite.options.yFlip ? 7 - y : y;

                    int tile = sprite.tile & (ppu->control->spriteSize ? 0xFE : 0xFF);
                    uint8_t colour_n = mmu->tiles[tile + tile_num].pixels[yF][xF];

                    if (!colour_n)
                        continue;
                    int xi = (mmu->read_byte(0xff43) + sprite.x + x) % 256;
                    int yi = (mmu->read_byte(0xff42) + y_pos + y) % 256;
                    int offset = 4 * (yi * background_width + xi);

                    if (offset >= background_pixels.size())
                        continue;
                    Colour colour = sprite.colourPalette[colour_n];
                    std::copy(colour.colours, colour.colours + 4, background_pixels.begin() + offset);
                }
            }
        }
    }
    SDL_UpdateTexture(background_texture, NULL, background_pixels.data(), this->background_width * 4);
}

void DebugRenderer::draw_tilemap() {
    for (int i = 0; i < 384; i++) {
        for (int y = 0; y < 8; y++) {
            for (int x = 0; x < 8; x++) {
                uint8_t colour_n = mmu->tiles[i].pixels[y][x];
                int offsetX = ((i * 8 + x) % tilemap_width);
                int offsetY = y + (int(i / 16)) * 8;
                int offset = 4 * (offsetY * tilemap_width + offsetX);

                Colour colour = mmu->palette_BGP[colour_n];
                std::copy(colour.colours, colour.colours + 4, tilemap_pixels.begin() + offset);
            }
        }
    }
    SDL_UpdateTexture(this->tilemap_texture, NULL, tilemap_pixels.data(), this->tilemap_width * 4);
}

void DebugRenderer::draw_text(int x_pos, int y_pos, std::string text) {
    SDL_Color textColor = {0, 0, 0, 0};
    if (!font) {
        return;
    }
    SDL_Surface *textSurface = TTF_RenderText_Solid(font, text.c_str(), 0, textColor);
    SDL_Texture *textTexture = SDL_CreateTextureFromSurface(renderer, textSurface);
    int text_width = textSurface->w;
    int text_height = textSurface->h;
    SDL_DestroySurface(textSurface);
    SDL_FRect renderQuad = {(float)x_pos, (float)y_pos, (float)text_width, (float)text_height};
    SDL_RenderTexture(renderer, textTexture, NULL, &renderQuad);
    SDL_DestroyTexture(textTexture);
}

void DebugRenderer::draw_status() {
    draw_text(viewport_width + 10, 0, "A: " + std::to_string(+registers->a));
    draw_text(viewport_width + 80, 0, "F: " + std::to_string(+registers->f));

    draw_text(viewport_width + 10, 20, "B: " + std::to_string(+registers->b));
    draw_text(viewport_width + 80, 20, "C: " + std::to_string(+registers->c));

    draw_text(viewport_width + 30, 40, "H: " + std::to_string(+registers->c));
    draw_text(viewport_width + 80, 40, "L: " + std::to_string(+registers->l));

    draw_text(viewport_width + 30, 60, "SP: " + std::to_string(+registers->sp));
    draw_text(viewport_width + 30, 80, "PC: " + std::to_string(+registers->pc));

    draw_text(viewport_width + 10, 100, "Ticks: " + std::to_string(+mmu->clock.t));

    draw_text(viewport_width + 10, 120, "IME: " + std::to_string(+interrupts->is_master_enabled()));
    draw_text(viewport_width + 80, 120, "HALT: " + std::to_string(+mmu->is_halted));

    draw_text(viewport_width + 150, 0,
              "IE:   " + to_hex_string(mmu->read_byte(0xFFFF)) + " (" +
                  std::bitset<8>(mmu->read_byte(0xFFFF)).to_string() + ")");
    draw_text(viewport_width + 150, 20,
              "IF:   " + to_hex_string(mmu->read_byte(0xFF0F)) + " (" +
                  std::bitset<8>(mmu->read_byte(0xFF0F)).to_string() + ")");
    draw_text(viewport_width + 150, 40,
              "LCDC: " + to_hex_string(mmu->read_byte(0xFF40)) + " (" +
                  std::bitset<8>(mmu->read_byte(0xFF40)).to_string() + ")");
    draw_text(viewport_width + 150, 60,
              "DIV:  " + to_hex_string(mmu->read_byte(0xFF04)) + " (" +
                  std::bitset<8>(mmu->read_byte(0xFF04)).to_string() + ")");
    draw_text(viewport_width + 150, 80,
              "TIMA: " + to_hex_string(mmu->read_byte(0xFF05)) + " (" +
                  std::bitset<8>(mmu->read_byte(0xFF05)).to_string() + ")");
    draw_text(viewport_width + 150, 100,
              "TMA:  " + to_hex_string(mmu->read_byte(0xFF06)) + " (" +
                  std::bitset<8>(mmu->read_byte(0xFF06)).to_string() + ")");
    draw_text(viewport_width + 150, 120,
              "TAC:  " + to_hex_string(mmu->read_byte(0xFF07)) + " (" +
                  std::bitset<8>(mmu->read_byte(0xFF07)).to_string() + ")");

    // Draw paused message
    if (this->status->isPaused) {
        this->draw_rectangle(window_width - 58, window_height - 22, 55, 20, {255, 0, 0, 100});
        draw_text(window_width - 55, window_height - 22, "STOPPED");
    }
}

void DebugRenderer::draw_rectangle(int x, int y, int width, int height, Colour color) {
    SDL_FRect rect = {(float)x, (float)y, (float)width, (float)height};

    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);
    SDL_RenderFillRect(renderer, &rect);
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderRect(renderer, &rect);
}

void DebugRenderer::draw_background_overflow() {
    int overflowX = std::max(*ppu->scrollX + viewport_width - background_width, 0);
    int overflowY = std::max(*ppu->scrollY + viewport_height - background_height, 0);

    this->draw_rectangle(background_rect.x + *ppu->scrollX, viewport_height + *ppu->scrollY, viewport_width - overflowX,
                         viewport_height, {255, 255, 255, 100});

    if (overflowX)
        this->draw_rectangle(background_rect.x, viewport_height + *ppu->scrollY, overflowX, viewport_height,
                             {255, 255, 255, 100});

    if (overflowY)
        this->draw_rectangle(background_rect.x + *ppu->scrollX, viewport_height, viewport_width - overflowX, overflowY,
                             {255, 255, 255, 100});

    if (overflowX && overflowY)
        this->draw_rectangle(background_rect.x, viewport_height, overflowX, overflowY, {255, 255, 255, 100});
}

void DebugRenderer::draw_spritemap() {
    auto draw_sprite = [this](MMU::Sprite sprite, int tile_off, int off_x, int off_y) {
        if (!sprite.ready)
            return;
        for (int x = 0; x < 8; x++) {
            uint8_t xF = sprite.options.xFlip ? 7 - x : x;
            for (int y = 0; y < 8; y++) {
                uint8_t yF = sprite.options.yFlip ? 7 - y : y;
                uint8_t colour_n = mmu->tiles[sprite.tile + tile_off].pixels[yF][xF];
                int offsetX = ((off_x + x) % spritemap_width);
                int offsetY = y + off_y;
                int offset = 4 * (offsetY * spritemap_width + offsetX);

                Colour colour = sprite.colourPalette[colour_n];
                std::copy(colour.colours, colour.colours + 4, spritemap_pixels.begin() + offset);
            }
        }
    };

    int row = 0;
    if (ppu->control->spriteSize) {
        for (int i = 0, row = 0; i < 20; i++) {
            draw_sprite(mmu->sprites[i], 0, i * 8, row * 8);
            draw_sprite(mmu->sprites[i], 1, i * 8, row * 8 + 8);
            if (((i + 1) % 5) == 0)
                row += 2;
        }
    } else {
        for (int i = 0, row = 0; i < 40; i++) {
            draw_sprite(mmu->sprites[i], 0, i * 8, row * 8);
            if (((i + 1) % 5) == 0)
                row++;
        }
    }

    SDL_UpdateTexture(spritemap_texture, NULL, spritemap_pixels.data(), this->spritemap_width * 4);
}















//cpu.cpp
CPU::CPU(Registers* registers, Interrupts* interrupts, MMU* memory) {
    this->memory = memory;
    this->interrupts = interrupts;
    this->registers = registers;
    this->instructions = new InstructionSet(registers, interrupts, memory);
}

void CPU::no_bootrom_init() {
    registers->a = 0x01;
    registers->f = 0xb0;
    registers->b = 0x00;
    registers->c = 0x13;
    registers->d = 0x00;
    registers->e = 0xd8;
    registers->h = 0x01;
    registers->l = 0x4d;

    registers->sp = 0xfffe;
    registers->pc = 0x0100;

    registers->set_flags(FLAG_ZERO | FLAG_HALF_CARRY | FLAG_CARRY, true);
    registers->set_flags(FLAG_SUBTRACT, false);

    memory->romDisabled = true;
    memory->memory[0xFF0F] = 0xE1;
    memory->write_byte(0xFF41, 0x80);
    memory->write_byte(0xFF40, 0x91);

    memory->timer.div = 0xD3;
    memory->timer.tima = 0x00;
    memory->timer.tma = 0x00;
    memory->timer.tac = 0xF8;
}

void CPU::step() {
    if (memory->is_halted) {
        memory->clock.t_instr = 4;
        return;
    }

    uint8_t instruction = this->memory->read_byte(registers->pc);

    if (!memory->trigger_halt_bug)
        registers->pc++;

    memory->trigger_halt_bug = false;

    instructions->execute(instruction);
}
















//cartridge.cpp
Cartridge::Cartridge(std::string rom, std::string save_file) {
    load_game_rom(rom);
    load_save_state(save_file);
}

void Cartridge::load_game_rom(std::string location) {
    std::ifstream GAME_ROM(location, std::ios::binary);
    GAME_ROM.seekg(0, std::ios::end);
    long size = GAME_ROM.tellg();
    if (size % (16 * 1024) != 0) {
        std::cout << "Size must be a multiple of 16 KB" << std::endl;
        return;
    }

    memory = new uint8_t[size];

    GAME_ROM.seekg(std::ios::beg);
    GAME_ROM.read((char *)memory, size);

    rom_banks_count = size / 0x4000;
    ram_banks_count = get_ram_banks_count(memory[0x149]);

    ram = new uint8_t[ram_banks_count * 0x2000];

    rom_title = std::string(memory + 0x134, memory + 0x143);
    cgb_game = memory[0x143] == 0x80 || memory[0x143] == 0xC0;
    mbc_type = memory[0x147];

    detect_mbc_type(memory[0x147]);

    this->printInfo();
}

void Cartridge::detect_mbc_type(uint8_t type) {
    switch (type) {
        case 0x00:
        case 0x08:
        case 0x09:
            mbc = new MBC0(memory);
            break;
        case 0x01:
        case 0x02:
        case 0x03:
            mbc = new MBC1(memory, ram, rom_banks_count, ram_banks_count);
            break;
        case 0x05:
        case 0x06:
            mbc = new MBC2(memory, ram, rom_banks_count, ram_banks_count);
            break;
        case 0x0F:
        case 0x10:
        case 0x11:
        case 0x12:
        case 0x13:
            mbc = new MBC3(memory, ram, rom_banks_count, ram_banks_count);
            break;
        case 0x19:
        case 0x1A:
        case 0x1B:
        case 0x1C:
        case 0x1D:
        case 0x1E:
            mbc = new MBC5(memory, ram, rom_banks_count, ram_banks_count);
            break;
        default:
            std::cout << "Unsupported MBC type: " << type << std::endl;
            exit(1);
    }
}

int Cartridge::get_ram_banks_count(uint8_t type) {
    switch (type) {
        case 0x00:
            return 0;
            break;
        case 0x01:
            return 0;
            break;
        case 0x02:
            return 1;
            break;
        case 0x03:
            return 4;
            break;
        case 0x04:
            return 16;
            break;
        case 0x05:
            return 8;
            break;
        default:
            std::cout << "Incorrect RAM type: " << type << std::endl;
            exit(1);
    }
}

void Cartridge::load_save_state(std::string save_file) {
    if (save_file.empty())
        return;

    std::ifstream SAVE(save_file, std::ios::binary);
    SAVE.seekg(0, std::ios::end);

    long size = SAVE.tellg();
    if (size != (0x7f * 0x2000 + sizeof(rom_title))) {
        std::cout << "Save file possibly corrupted. Save not loaded." << std::endl;
        return;
    }

    char save_title[16];
    SAVE.seekg(0, std::ios::beg);
    SAVE.read((char *)save_title, sizeof(save_title));
    std::cout << "Save file " << save_title << std::endl;
    if (rom_title != save_title) {
        std::cout << "This save file is not for this rom. Save not loaded." << std::endl;
        return;
    }
    SAVE.seekg(sizeof(save_title));
    SAVE.read((char *)ram, 0x7f * 0x2000);

    std::cout << "Save file loaded successfully" << std::endl;
}

void Cartridge::write_save_state() {
    std::filesystem::create_directory("saves");

    auto t = std::time(nullptr);
    auto tm = *std::localtime(&t);
    std::ostringstream oss;
    oss << "saves/" << rom_title << "_" << std::put_time(&tm, "%d-%m-%Y %H-%M-%S") << ".save";
    std::string filename = oss.str();

    std::ofstream out(filename, std::ios_base::binary);

    size_t title_length = rom_title.size();
    out.write(reinterpret_cast<const char *>(&title_length), sizeof(title_length));
    out.write(rom_title.c_str(), title_length);

    // Write the RAM data
    out.write(reinterpret_cast<const char *>(ram), sizeof(uint8_t) * (0x7f * 0x2000));

    std::cout << "Saved state to: " << filename << std::endl;
}

void Cartridge::printInfo() {
    std::cout << "Rom Title: " << rom_title << std::endl;
    std::cout << "CGB Game: " << (cgb_game ? "Yes" : "No") << std::endl;
    std::cout << "MBC: " << +mbc_type << std::endl;
    std::cout << "ROM Banks: " << rom_banks_count << std::endl;
    std::cout << "RAM Banks: " << ram_banks_count << std::endl;
}























// apu.cpp
APU::APU(Status *status, MMU *mmu) {
    this->status = status;
    this->mmu = mmu;
    init_audio();
}

void APU::init_audio() {
    SDL_InitSubSystem(SDL_INIT_AUDIO);
    const SDL_AudioSpec spec = {SDL_AUDIO_U8, 2, audio_freq};
    SDL_AudioStream *stream = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, audio_callback, this);
    SDL_ResumeAudioDevice(SDL_GetAudioStreamDevice(stream));
}

void APU::frame_sequencer_action(FrameSequencer *sequencer) {
    sequencer->frame_timer++;
    if (sequencer->frame_timer == 8192) {
        sequencer->frame_timer = 0;
        sequencer->frame_sequence++;
        sequencer->frame_sequence %= 8;

        sequencer->trigger_length = sequencer->frame_sequence % 2 == 0;
        sequencer->trigger_envelope = sequencer->frame_sequence == 7;
        sequencer->trigger_sweep = sequencer->frame_sequence == 2 || sequencer->frame_sequence == 6;
    } else {
        sequencer->trigger_length = false;
        sequencer->trigger_envelope = false;
        sequencer->trigger_sweep = false;
    }
}

bool APU::timer_action(Frequency *frequency) {
    if (frequency->freq_timer <= 0) {
        uint16_t wavelen = ((frequency->nrx4.frequency_msb << 8) | frequency->nrx3.frequency_lsb);
        frequency->freq_timer = 4 * (2048 - wavelen);
        return true;
    } else
        frequency->freq_timer--;
    return false;
}

void APU::duty_action(Frequency *frequency) {
    frequency->duty++;
    frequency->duty %= 8;
}

bool APU::length_timer_action(Frequency *frequency, FrameSequencer *sequencer) {
    if (sequencer->trigger_length && frequency->nrx4.length_enable && sequencer->length_timer) {
        sequencer->length_timer--;
        if (sequencer->length_timer <= 0)
            return false;
    }
    return true;
}

void APU::envelope_action(Envelope *envelope, FrameSequencer *sequencer) {
    if (sequencer->trigger_envelope && envelope->enabled && envelope->nrx2.period) {
        envelope->timer--;
        if (envelope->timer <= 0) {
            envelope->timer = envelope->nrx2.period;
            int direction = envelope->nrx2.direction ? 1 : -1;
            int new_volume = envelope->volume + direction;
            if (new_volume >= 0 && new_volume <= 0x0F)
                envelope->volume = new_volume;
            else
                envelope->enabled = false;
        }
    }
}

// Sweep -> Timer -> Duty -> Length Counter -> Envelope -> Mixer
uint8_t APU::get_ch1_sample() {
    // Load all options from memory
    // mmu->read_byte(0xFF15)// NR20
    ch1.nrx1.value = mmu->read_byte(0xFF11);            // NR11
    ch1.envelope.nrx2.value = mmu->read_byte(0xFF12);   // NR12
    ch1.frequency.nrx3.value = mmu->read_byte(0xFF13);  // NR13
    ch1.frequency.nrx4.value = mmu->read_byte(0xFF14);  // NR14

    if (ch1.frequency.nrx4.trigger)
        reset_ch1();

    bool triggered_timer = timer_action(&ch1.frequency);
    if (triggered_timer)
        duty_action(&ch1.frequency);
    frame_sequencer_action(&ch1.sequencer);

    ch1.enabled &= length_timer_action(&ch1.frequency, &ch1.sequencer);

    if (ch1.sequencer.trigger_envelope)
        envelope_action(&ch1.envelope, &ch1.sequencer);

    uint8_t sample = duties[ch1.nrx1.duty][ch1.frequency.duty];
    return sample * ch1.envelope.volume * ch1.enabled;
}

// Timer -> Duty -> Length Counter -> Envelope -> Mixer
uint8_t APU::get_ch2_sample() {
    // Load all options from memory
    // mmu->read_byte(0xFF15)// NR20
    ch2.nrx1.value = mmu->read_byte(0xFF16);            // NR21
    ch2.envelope.nrx2.value = mmu->read_byte(0xFF17);   // NR22
    ch2.frequency.nrx3.value = mmu->read_byte(0xFF18);  // NR23
    ch2.frequency.nrx4.value = mmu->read_byte(0xFF19);  // NR24

    if (ch2.frequency.nrx4.trigger)
        reset_ch2();

    // Execute all the channel actions
    bool triggered_timer = timer_action(&ch2.frequency);
    if (triggered_timer)
        duty_action(&ch2.frequency);

    frame_sequencer_action(&ch2.sequencer);

    ch2.enabled &= length_timer_action(&ch2.frequency, &ch2.sequencer);

    if (ch2.sequencer.trigger_envelope)
        envelope_action(&ch2.envelope, &ch2.sequencer);

    // Create sample
    uint8_t sample = duties[ch2.nrx1.duty][ch2.frequency.duty];
    return sample * ch2.envelope.volume * ch2.enabled;
}

// Wave: Timer -> Wave -> Length Counter -> Volume -> Mixer
uint8_t APU::get_ch3_sample() {
    // Load all options from memory
    wave.nr30.value = mmu->read_byte(0xFF1A);            // NR30
    wave.nr31.value = mmu->read_byte(0xFF1B);            // NR32
    wave.nr32.value = mmu->read_byte(0xFF1C);            // NR32
    wave.frequency.nrx3.value = mmu->read_byte(0xFF1D);  // NR33
    wave.frequency.nrx4.value = mmu->read_byte(0xFF1E);  // NR34

    // Reset channel state
    if (wave.frequency.nrx4.trigger)
        reset_ch3();

    // Execute all the channel actions
    frame_sequencer_action(&wave.sequencer);

    // Timer action
    bool triggered_timer = timer_action(&wave.frequency);

    // Wave action
    if (triggered_timer)
        ++wave.sample %= 32;

    uint8_t sample = mmu->read_byte(0xff30 + (wave.sample / 2));
    if (wave.sample % 2)
        sample = sample & 0xf;
    else
        sample = sample >> 4;

    // Length Counter action
    wave.enabled &= length_timer_action(&wave.frequency, &wave.sequencer);

    // Volume action
    int shift_vol = wave.nr32.volume ? wave.nr32.volume - 1 : 4;
    sample >>= shift_vol;

    return sample * wave.enabled * wave.nr30.dac_power;
}

// Noise: Timer -> LFSR -> Length Counter -> Envelope -> Mixer
uint8_t APU::get_ch4_sample() {
    // Load all options from memory
    noise.nrx1.value = mmu->read_byte(0xFF20);            // NR41
    noise.envelope.nrx2.value = mmu->read_byte(0xFF21);   // NR42
    noise.nr43.value = mmu->read_byte(0xFF22);            // NR43
    noise.frequency.nrx4.value = mmu->read_byte(0xFF23);  // NR44

    if (noise.frequency.nrx4.trigger)
        reset_ch4();

    // Execute all the channel actions
    frame_sequencer_action(&noise.sequencer);

    // Timer and LFSR action
    noise.frequency.freq_timer--;
    if (noise.frequency.freq_timer <= 0) {
        noise.frequency.freq_timer = divisor[noise.nr43.divisor] << noise.nr43.clock_shift;
        uint8_t xor_res = (noise.lfsr & 0x1) ^ ((noise.lfsr & 0x2) >> 1);
        noise.lfsr = (noise.lfsr >> 1) | (xor_res << 14);

        if (noise.nr43.width_mode) {
            noise.lfsr &= ~(1 << 6);
            noise.lfsr |= (xor_res << 6);
        }
    }

    // Length Counter action
    noise.enabled &= length_timer_action(&noise.frequency, &noise.sequencer);

    // Envelope action
    envelope_action(&noise.envelope, &noise.sequencer);

    uint8_t sample = (~noise.lfsr & 0x1) * noise.envelope.volume;
    return sample * noise.enabled;
}

void APU::reset_ch1() {
    ch1.frequency.nrx4.trigger = 0;
    mmu->write_byte(0xFF14, ch1.frequency.nrx4.value);

    ch1.envelope.volume = ch1.envelope.nrx2.init_vol;
    ch1.enabled = true;
    if (ch1.nrx1.length_load)
        ch1.sequencer.length_timer = 64 - ch1.nrx1.length_load;
    ch1.envelope.enabled = true;
    // ch1.envelope.timer = ch1.envelope.nrx2.period;
}

void APU::reset_ch2() {
    // Reset trigger
    ch2.frequency.nrx4.trigger = 0;
    mmu->write_byte(0xFF19, ch2.frequency.nrx4.value);

    ch2.enabled = true;

    if (!ch2.sequencer.length_timer)
        ch2.sequencer.length_timer = 64 - ch2.nrx1.length_load;

    ch2.envelope.volume = ch2.envelope.nrx2.init_vol;
    ch2.envelope.enabled = true;
}

void APU::reset_ch3() {
    // Reset trigger
    wave.frequency.nrx4.trigger = 0;
    mmu->write_byte(0xFF1E, wave.frequency.nrx4.value);

    wave.enabled = true;
    wave.sample = 0;
    if (!wave.sequencer.length_timer)
        wave.sequencer.length_timer = 256 - wave.nr31.length_load;
}

void APU::reset_ch4() {
    // Reset trigger
    noise.frequency.nrx4.trigger = 0;
    mmu->write_byte(0xFF23, noise.frequency.nrx4.value);

    if (!noise.sequencer.length_timer)
        noise.sequencer.length_timer = 64 - noise.nrx1.length_load;

    noise.enabled = true;

    noise.lfsr = 0x7fff;
    noise.envelope.volume = noise.envelope.nrx2.init_vol;
    noise.envelope.enabled = true;
}

uint8_t APU::get_next_sample() {
    uint8_t ch1, ch2, ch3, ch4 = 0;

    for (int i = 0; i <= sample_rate; i++) {
        ch1 = get_ch1_sample();
        ch2 = get_ch2_sample();
        ch3 = get_ch3_sample();
        ch4 = get_ch4_sample();
    }

    if (status->isPaused || !status->soundEnabled)
        return 0x00;

    return ch1 + ch2 + ch3 + ch4;
}

void audio_callback(void *_sound, SDL_AudioStream *_stream, int _additional_amount, int _length) {
    uint8_t *stream = (uint8_t *)_stream;
    APU *sound = (APU *)_sound;
    int length = _length / sizeof(stream[0]);

    uint8_t *data = SDL_stack_alloc(uint8_t, _length);
    for (int i = 0; i < _length; i += 2) {
        // TODO: Change to support stereo properly
        uint8_t sample = sound->get_next_sample();
        data[i] = sample;
        data[i + 1] = sample;
    }
    SDL_PutAudioStreamData(_stream, data, _length);
    SDL_stack_free(data);
}
