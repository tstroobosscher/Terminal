//
// RA4 - Reset
// RA8 - CS
// RP9 - SPI Out
// RP8 - SPI In
// RP20 - SPI Clock
//
#define VNC1L_RESET_TRIS    TRISAbits.TRISA4
#define VNC1L_RESET_LAT     LATAbits.LATA4
#define VNC1L_RESET_PORT    PORTAbits.RA4

#define VNC1L_CS_TRIS       TRISAbits.TRISA8   
#define VNC1L_CS_LAT        LATAbits.LATA8
#define VNC1L_CS_PORT       PORTAbits.RA8

#define USB_HID_MOUSE_LEFT  0x01     // Mouse button codes
#define USB_HID_MOUSE_RIGHT 0x02

// defines for USB status byte
#define USB_LEFT_CTRL   0b00000001
#define USB_LEFT_SHIFT  0b00000010
#define USB_LEFT_ALT    0b00000100
#define USB_LEFT_WIN    0b00001000
#define USB_RIGHT_CTRL  0b00010000
#define USB_RIGHT_SHIFT 0b00100000
#define USB_RIGHT_ALT   0b01000000
#define USB_RIGHT_WIN   0b10000000

extern int mousex,mousey;

extern int Lastbutton;
extern int Lastcode;
extern int Laststat;
extern char LastKey;

extern int Code2;

typedef struct
{
    unsigned char key;
    unsigned char unmodified;
    unsigned char modified;
} HID_KEY_TRANSLATION_TABLE_ENTRY;


typedef enum
{
    USB_HID_KEYBOARD_KEYPAD_RESERVED_NO_EVENT_INDICATED                      = 0x00,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_ERROR_ROLL_OVER                         = 0x01,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_POST_FAIL                               = 0x02,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_ERROR_UNDEFINED                         = 0x03,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_A                                       = 0x04,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_B                                       = 0x05,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_C                                       = 0x06,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_D                                       = 0x07,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_E                                       = 0x08,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_F                                       = 0x09,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_G                                       = 0x0A,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_H                                       = 0x0B,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_I                                       = 0x0C,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_J                                       = 0x0D,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_K                                       = 0x0E,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_L                                       = 0x0F,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_M                                       = 0x10,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_N                                       = 0x11,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_O                                       = 0x12,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_P                                       = 0x13,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_Q                                       = 0x14,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_R                                       = 0x15,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_S                                       = 0x16,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_T                                       = 0x17,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_U                                       = 0x18,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_V                                       = 0x19,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_W                                       = 0x1A,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_X                                       = 0x1B,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_Y                                       = 0x1C,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_Z                                       = 0x1D,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_1_AND_EXCLAMATION_POINT                 = 0x1E,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_2_AND_AT                                = 0x1F,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_3_AND_HASH                              = 0x20,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_4_AND_DOLLAR                            = 0x21,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_5_AND_PERCENT                           = 0x22,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_6_AND_CARROT                            = 0x23,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_7_AND_AMPERSAND                         = 0x24,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_8_AND_ASTERISK                          = 0x25,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_9_AND_OPEN_PARENTHESIS                  = 0x26,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_0_AND_CLOSE_PARENTHESIS                 = 0x27,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_RETURN_ENTER                            = 0x28,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_ESCAPE                                  = 0x29,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_DELETE                                  = 0x2A,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_TAB                                     = 0x2B,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_SPACEBAR                                = 0x2C,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_MINUS_AND_UNDERSCORE                    = 0x2D,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_EQUAL_AND_PLUS                          = 0x2E,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_OPEN_BRACKET_AND_OPEN_CURLY_BRACE       = 0x2F,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_CLOSE_BRACKET_AND_CLOSE_CURLY_BRACE     = 0x30,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_BACK_SLASH_AND_PIPE                     = 0x31,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_NON_US_HASH_AND_TILDE                   = 0x32,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_SEMICOLON_AND_COLON                     = 0x33,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_APOSTROPHE_AND_QUOTE                    = 0x34,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_GRAVE_ACCENT_AND_TILDE                  = 0x35,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_COMMA_AND_LESS_THAN                     = 0x36,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_PERIOD_AND_GREATER_THAN                 = 0x37,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_FORWARD_SLASH_AND_QUESTION_MARK         = 0x38,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_CAPS_LOCK                               = 0x39,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_F1                                      = 0x3A,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_F2                                      = 0x3B,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_F3                                      = 0x3C,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_F4                                      = 0x3D,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_F5                                      = 0x3E,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_F6                                      = 0x3F,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_F7                                      = 0x40,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_F8                                      = 0x41,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_F9                                      = 0x42,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_F10                                     = 0x43,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_F11                                     = 0x44,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_F12                                     = 0x45,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_PRINT_SCREEN                            = 0x46,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_SCROLL_LOCK                             = 0x47,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_PAUSE                                   = 0x48,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_INSERT                                  = 0x49,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_HOME                                    = 0x4A,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_PAGE_UP                                 = 0x4B,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_DELETE_FORWARD                          = 0x4C,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_END                                     = 0x4D,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_PAGE_DOWN                               = 0x4E,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_RIGHT_ARROW                             = 0x4F,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_LEFT_ARROW                              = 0x50,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_DOWN_ARROW                              = 0x51,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_UP_ARROW                                = 0x52,
    USB_HID_KEYBOARD_KEYPAD_KEYPAD_NUM_LOCK_AND_CLEAR                        = 0x53,
    USB_HID_KEYBOARD_KEYPAD_KEYPAD_BACK_SLASH                                = 0x54,
    USB_HID_KEYBOARD_KEYPAD_KEYPAD_ASTERISK                                  = 0x55,
    USB_HID_KEYBOARD_KEYPAD_KEYPAD_MINUS                                     = 0x56,
    USB_HID_KEYBOARD_KEYPAD_KEYPAD_PLUS                                      = 0x57,
    USB_HID_KEYBOARD_KEYPAD_KEYPAD_ENTER                                     = 0x58,
    USB_HID_KEYBOARD_KEYPAD_KEYPAD_1_AND_END                                 = 0x59,
    USB_HID_KEYBOARD_KEYPAD_KEYPAD_2_AND_DOWN_ARROW                          = 0x5A,
    USB_HID_KEYBOARD_KEYPAD_KEYPAD_3_AND_PAGE_DOWN                           = 0x5B,
    USB_HID_KEYBOARD_KEYPAD_KEYPAD_4_AND_LEFT_ARROW                          = 0x5C,
    USB_HID_KEYBOARD_KEYPAD_KEYPAD_5                                         = 0x5D,
    USB_HID_KEYBOARD_KEYPAD_KEYPAD_6_AND_RIGHT_ARROW                         = 0x5E,
    USB_HID_KEYBOARD_KEYPAD_KEYPAD_7_AND_HOME                                = 0x5F,
    USB_HID_KEYBOARD_KEYPAD_KEYPAD_8_AND_UP_ARROW                            = 0x60,
    USB_HID_KEYBOARD_KEYPAD_KEYPAD_9_AND_PAGE_UP                             = 0x61,
    USB_HID_KEYBOARD_KEYPAD_KEYPAD_0_AND_INSERT                              = 0x62,
    USB_HID_KEYBOARD_KEYPAD_KEYPAD_PERIOD_AND_DELETE                         = 0x63,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_NON_US_FORWARD_SLASH_AND_PIPE           = 0x64,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_APPLICATION                             = 0x65,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_POWER                                   = 0x66,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_EQUAL_SIZE                              = 0x67,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_F13                                     = 0x68,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_F14                                     = 0x69,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_F15                                     = 0x6A,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_F16                                     = 0x6B,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_F17                                     = 0x6C,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_F18                                     = 0x6D,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_F19                                     = 0x6E,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_F20                                     = 0x6F,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_F21                                     = 0x70,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_F22                                     = 0x71,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_F23                                     = 0x72,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_F24                                     = 0x73,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_EXECUTE                                 = 0x74,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_HELP                                    = 0x75,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_MENU                                    = 0x76,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_SELECT                                  = 0x77,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_STOP                                    = 0x78,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_AGAIN                                   = 0x79,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_UNDO                                    = 0x7A,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_CUT                                     = 0x7B,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_COPY                                    = 0x7C,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_PASTE                                   = 0x7D,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_FIND                                    = 0x7E,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_MUTE                                    = 0x7F,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_VOLUME_UP                               = 0x80,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_VOLUME_DOWN                             = 0x81,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_LOCKING_CAPS_LOCK                       = 0x82,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_LOCKING_NUM_LOCK                        = 0x83,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_LOCKING_SCROLL_LOCK                     = 0x84,
    USB_HID_KEYBOARD_KEYPAD_KEYPAD_COMMA                                     = 0x85,
    USB_HID_KEYBOARD_KEYPAD_KEYPAD_EQUAL_SIGN                                = 0x86,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_INTERNATIONAL1                          = 0x87,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_INTERNATIONAL2                          = 0x88,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_INTERNATIONAL3                          = 0x89,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_INTERNATIONAL4                          = 0x8A,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_INTERNATIONAL5                          = 0x8B,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_INTERNATIONAL6                          = 0x8C,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_INTERNATIONAL7                          = 0x8D,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_INTERNATIONAL8                          = 0x8E,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_INTERNATIONAL9                          = 0x8F,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_LANG1                                   = 0x90,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_LANG2                                   = 0x91,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_LANG3                                   = 0x92,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_LANG4                                   = 0x93,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_LANG5                                   = 0x94,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_LANG6                                   = 0x95,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_LANG7                                   = 0x96,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_LANG8                                   = 0x97,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_LANG9                                   = 0x98,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_ALTERNATE_ERASE                         = 0x99,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_SYS_REQ_ATTENTION                       = 0x9A,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_CANCEL                                  = 0x9B,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_CLEAR                                   = 0x9C,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_PRIOR                                   = 0x9D,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_RETURN                                  = 0x9E,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_SEPARATOR                               = 0x9F,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_OUT                                     = 0xA0,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_OPER                                    = 0xA1,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_CLEAR_AGAIN                             = 0xA2,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_CR_SEL_PROPS                            = 0xA3,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_EX_SEL                                  = 0xA4,
    /* Reserved                                                                         = 0xA5-0xAF */
    USB_HID_KEYBOARD_KEYPAD_KEYPAD_00                                        = 0xB0,
    USB_HID_KEYBOARD_KEYPAD_KEYPAD_000                                       = 0xB1,
    USB_HID_KEYBOARD_KEYPAD_THOUSANDS_SEPARATOR                              = 0xB2,
    USB_HID_KEYBOARD_KEYPAD_DECIMAL_SEPARATOR                                = 0xB3,
    USB_HID_KEYBOARD_KEYPAD_CURRENCY_UNIT                                    = 0xB4,
    USB_HID_KEYBOARD_KEYPAD_CURRENTY_SUB_UNIT                                = 0xB5,
    USB_HID_KEYBOARD_KEYPAD_KEYPAD_OPEN_PARENTHESIS                          = 0xB6,
    USB_HID_KEYBOARD_KEYPAD_KEYPAD_CLOSE_PARENTHESIS                         = 0xB7,
    USB_HID_KEYBOARD_KEYPAD_KEYPAD_OPEN_CURLY_BRACE                          = 0xB8,
    USB_HID_KEYBOARD_KEYPAD_KEYPAD_CLOSE_CURLY_BRACE                         = 0xB9,
    USB_HID_KEYBOARD_KEYPAD_KEYPAD_TAB                                       = 0xBA,
    USB_HID_KEYBOARD_KEYPAD_KEYPAD_BACKSPACE                                 = 0xBB,
    USB_HID_KEYBOARD_KEYPAD_KEYPAD_A                                         = 0xBC,
    USB_HID_KEYBOARD_KEYPAD_KEYPAD_B                                         = 0xBD,
    USB_HID_KEYBOARD_KEYPAD_KEYPAD_C                                         = 0xBE,
    USB_HID_KEYBOARD_KEYPAD_KEYPAD_D                                         = 0xBF,
    USB_HID_KEYBOARD_KEYPAD_KEYPAD_E                                         = 0xC0,
    USB_HID_KEYBOARD_KEYPAD_KEYPAD_F                                         = 0xC1,
    USB_HID_KEYBOARD_KEYPAD_KEYPAD_XOR                                       = 0xC2,
    USB_HID_KEYBOARD_KEYPAD_KEYPAD_CARROT                                    = 0xC3,
    USB_HID_KEYBOARD_KEYPAD_KEYPAD_PERCENT_SIGN                              = 0xC4,
    USB_HID_KEYBOARD_KEYPAD_KEYPAD_LESS_THAN                                 = 0xC5,
    USB_HID_KEYBOARD_KEYPAD_KEYPAD_GREATER_THAN                              = 0xC6,
    USB_HID_KEYBOARD_KEYPAD_KEYPAD_AMPERSAND                                 = 0xC7,
    USB_HID_KEYBOARD_KEYPAD_KEYPAD_DOUBLE_AMPERSAND                          = 0xC8,
    USB_HID_KEYBOARD_KEYPAD_KEYPAD_PIPE                                      = 0xC9,
    USB_HID_KEYBOARD_KEYPAD_KEYPAD_DOUBLE_PIPE                               = 0xCA,
    USB_HID_KEYBOARD_KEYPAD_KEYPAD_COLON                                     = 0xCB,
    USB_HID_KEYBOARD_KEYPAD_KEYPAD_HASH                                      = 0xCC,
    USB_HID_KEYBOARD_KEYPAD_KEYPAD_SPACE                                     = 0xCD,
    USB_HID_KEYBOARD_KEYPAD_KEYPAD_AT                                        = 0xCE,
    USB_HID_KEYBOARD_KEYPAD_KEYPAD_EXCLAMATION_POINT                         = 0xCF,
    USB_HID_KEYBOARD_KEYPAD_KEYPAD_MEMORY_STORE                              = 0xD0,
    USB_HID_KEYBOARD_KEYPAD_KEYPAD_MEMORY_RECALL                             = 0xD1,
    USB_HID_KEYBOARD_KEYPAD_KEYPAD_MEMORY_CLEAR                              = 0xD2,
    USB_HID_KEYBOARD_KEYPAD_KEYPAD_MEMORY_ADD                                = 0xD3,
    USB_HID_KEYBOARD_KEYPAD_KEYPAD_MEMORY_SUBTRACT                           = 0xD4,
    USB_HID_KEYBOARD_KEYPAD_KEYPAD_MEMORY_MULTIPLY                           = 0xD5,
    USB_HID_KEYBOARD_KEYPAD_KEYPAD_MEMORY_DIVIDE                             = 0xD6,
    USB_HID_KEYBOARD_KEYPAD_KEYPAD_PLUS_MINUS                                = 0xD7,
    USB_HID_KEYBOARD_KEYPAD_KEYPAD_CLEAR                                     = 0xD8,
    USB_HID_KEYBOARD_KEYPAD_KEYPAD_CLEAR_ENTRY                               = 0xD9,
    USB_HID_KEYBOARD_KEYPAD_KEYPAD_BINARY                                    = 0xDA,
    USB_HID_KEYBOARD_KEYPAD_KEYPAD_OCTAL                                     = 0xDB,
    USB_HID_KEYBOARD_KEYPAD_KEYPAD_DECIMAL                                   = 0xDC,
    USB_HID_KEYBOARD_KEYPAD_KEYPAD_HEXADECIMAL                               = 0xDD,
    /* Reserved                                                                         = 0xDE-0xDF */
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_LEFT_CONTROL                            = 0xE0,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_LEFT_SHIFT                              = 0xE1,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_LEFT_ALT                                = 0xE2,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_LEFT_GUI                                = 0xE3,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_RIGHT_CONTROL                           = 0xE4,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_RIGHT_SHIFT                             = 0xE5,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_RIGHT_ALT                               = 0xE6,
    USB_HID_KEYBOARD_KEYPAD_KEYBOARD_RIGHT_GUI                               = 0xE7
    //0xE8-0xFFFF reserved
} USB_HID_KEYBOARD_KEYPAD;
//
// This translates USB keys to HIL keys
//
static const HID_KEY_TRANSLATION_TABLE_ENTRY keyTranslationTable[] = 
{
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_A,                                          0x5A ,0x6C },
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_B,                                          0x30 ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_C,                                          0x34 ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_D,                                          0x56 ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_E,                                          0x68 ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_F,                                          0x54 ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_G,                                          0x52 ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_H,                                          0x50 ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_I,                                          0xC0 ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_J,                                          0xD0 ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_K,                                          0xD2 ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_L,                                          0xD4 ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_M,                                          0xE0 ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_N,                                          0xF0 ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_O,                                          0xC2 ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_P,                                          0xC4 ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_Q,                                          0x6C ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_R,                                          0x66 ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_S,                                          0x58 ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_T,                                          0x64 ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_U,                                          0x60 ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_V,                                          0x32 ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_W,                                          0x6A ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_X,                                          0x36 ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_Y,                                          0x62 ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_Z,                                          0x38 ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_1_AND_EXCLAMATION_POINT,                    0x7C ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_2_AND_AT,                                   0x7A ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_3_AND_HASH,                                 0x78 ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_4_AND_DOLLAR,                               0x76 ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_5_AND_PERCENT,                              0x74 ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_6_AND_CARROT,                               0x72 ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_7_AND_AMPERSAND,                            0x70 ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_8_AND_ASTERISK,                             0xB0 ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_9_AND_OPEN_PARENTHESIS,                     0xB2 ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_0_AND_CLOSE_PARENTHESIS,                    0xB4 ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_MINUS_AND_UNDERSCORE,                       0xB6 ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_EQUAL_AND_PLUS,                             0xB8 ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_OPEN_BRACKET_AND_OPEN_CURLY_BRACE,          0xC8 ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_CLOSE_BRACKET_AND_CLOSE_CURLY_BRACE,        0xC6 ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_BACK_SLASH_AND_PIPE,                        0xCA ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_NON_US_HASH_AND_TILDE,                      0x7E ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_SEMICOLON_AND_COLON,                        0xD6 ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_APOSTROPHE_AND_QUOTE,                       0xD8 ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_GRAVE_ACCENT_AND_TILDE,                     0x7E ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_COMMA_AND_LESS_THAN,                        0xE2 ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_PERIOD_AND_GREATER_THAN,                    0xE4 ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_FORWARD_SLASH_AND_QUESTION_MARK,            0xE6 ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_SPACEBAR,                                   0xF2 ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_CAPS_LOCK,                                  0x5E ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_LEFT_SHIFT,                                 0x0A ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_LEFT_ALT,                                   0x07 ,0x00 }, // Left extend
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_RIGHT_SHIFT,                                0x08 ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_LEFT_CONTROL,                               0x0C ,0x00 },
    //{ USB_HID_KEYBOARD_KEYPAD_KEYBOARD_RIGHT_CONTROL,                              0x0C ,0x00 },
    
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_DELETE_FORWARD,                             0xCE ,0xBE },
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_RETURN_ENTER,                               0xDA ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_INSERT,                                     0xCC ,0xBC }, // Insert char / line
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_DELETE,                                     0xBA ,0xBE }, // Delete char /Line
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_RIGHT_ARROW,                                0xFE ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_LEFT_ARROW,                                 0xF8 ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_UP_ARROW,                                   0xFC ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_DOWN_ARROW,                                 0xFA ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_HOME,                                       0xDC ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_END,                                        0xEA ,0x00 },    // Select
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_TAB,                                        0x4C ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_PAGE_UP,                                    0xDE ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_PAGE_DOWN,                                  0xEE ,0x00 },

    { USB_HID_KEYBOARD_KEYPAD_KEYPAD_1_AND_END,                                    0x20 ,0x00 },    // Keypad 1
    { USB_HID_KEYBOARD_KEYPAD_KEYPAD_2_AND_DOWN_ARROW,                             0x24 ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYPAD_3_AND_PAGE_DOWN,                              0x28 ,0x00 },    // 
    { USB_HID_KEYBOARD_KEYPAD_KEYPAD_4_AND_LEFT_ARROW,                             0x10 ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYPAD_5,                                            0x14 ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYPAD_6_AND_RIGHT_ARROW,                            0x18 ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYPAD_7_AND_HOME,                                   0x1A ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYPAD_8_AND_UP_ARROW,                               0x12 ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYPAD_9_AND_PAGE_UP,                                0x16 ,0x00 },    //
    { USB_HID_KEYBOARD_KEYPAD_KEYPAD_0_AND_INSERT,                                 0x2C, 0x00 },                     
    { USB_HID_KEYBOARD_KEYPAD_KEYPAD_PERIOD_AND_DELETE,                            0x48, 0x00 },

    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_SCROLL_LOCK,                                0x9C ,0x00 },    // Stop

    { USB_HID_KEYBOARD_KEYPAD_KEYPAD_PLUS,                                         0x1E ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYPAD_MINUS,                                        0x2E ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYPAD_ENTER,                                        0xDA ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_ESCAPE,                                     0x3E ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_PAUSE,                                      0x0E ,0x00 },    // Break
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_PRINT_SCREEN,                               0x90, 0x00}, 
    { USB_HID_KEYBOARD_KEYPAD_KEYPAD_NUM_LOCK_AND_CLEAR,                           0xA0, 0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYPAD_BACK_SLASH,                                   0x22, 0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYPAD_ASTERISK,                                     0x26, 0x00 },
    
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_F1,                                         0x98 ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_F2,                                         0x96 ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_F3,                                         0x94 ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_F4,                                         0x92 ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_F5,                                         0xA2 ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_F6,                                         0xA4 ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_F7,                                         0xA6 ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_F8,                                         0xA8 ,0x00 },
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_F9,                                         0x4A ,0xAC },
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_F10,                                        0x42 ,0xAE },
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_F11,                                        0x46 ,0x9E },
    { USB_HID_KEYBOARD_KEYPAD_KEYBOARD_F12,                                        0x4E ,0x00 },
      
};

int USBKeyboardTasks(char *packet);
int USBMouseTasks(char *packet);
int USBTasks(void);