#ifndef MAIN_H
#define MAIN_H

#include <avr/io.h>
#include <avr/interrupt.h>
#include <avr/pgmspace.h>
#include <avr/sleep.h>
#include "i2c.h"
#include "ssd1306.h"

#define F_CPU 9600000UL

#define LCD_I2C_ADR 0x78

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 32
#define BUFF_SIZE (SCREEN_WIDTH * SCREEN_HEIGHT / 8)

#define ENERGY_DISSIPATION 0.6
#define MAX_SPEED 40
#define BALL_W 2
#define BALL_H 2
#define ROWS 3
#define BORDER_WIDTH 0

#define BUTTON_RIGHT PB1
#define BUTTON_LEFT PB2

#define ABS(a) ((a >= 0) ? a : (-1 * a))
#define BALL_IN_FINISH(level, ball) ((ball.x >= level->end_x) && \
                                   (ball.y >= level->end_y) && \
                                   (ball.x + BALL_W <= level->end_x + level->end_w) && \
                                   (ball.y + BALL_H <= level->end_y + level->end_h))

typedef struct {
    short int x;
    short int y;
    short int v_x;
    short int v_y;
} Ball;

typedef struct {
    const uint8_t * map;
    const uint8_t * number_image;
    const short int start_x;
    const short int start_y;
    const short int end_x;
    const short int end_y;
    const uint8_t end_w;
    const uint8_t end_h;
} Level;

extern int8_t force_x, force_y;
extern uint8_t flag, flag2;
extern uint8_t stay_on_level;

void init(void);
int abs_(int n);
void set_force(void);
void set_dot_on(size_t x, size_t y);
void set_dot_off(size_t x, size_t y);
uint8_t check_cell(const uint8_t* map, short int x, short int y);
void clear_ball(Ball* ball);
uint8_t in_ball(const Ball ball, short int pos);
void draw_ball(Ball* ball);
void simple_move_ball(Ball* ball);
void bounce_ball(Ball* ball, uint8_t direction);
void get_ball_force_affected(Ball* ball);
void move_ball_one_step(const uint8_t* map, Ball* ball, uint8_t direction);
void move_ball(const uint8_t* map, Ball* ball);

void new_render(void);
void new_render_game(const uint8_t* map, const Ball* ball);
void render_game(const uint8_t* map, const Ball ball);
void render_blankmap(void);
void intro(void);
void print_byte(uint8_t var);
uint8_t GetMapByte(const uint8_t* map, int pos);
void PrintLevelLabel(const Level * level);
void InitiateLevel(const Level * level);

extern const uint8_t main_title[512];
extern const uint8_t map_lab1[512];
extern const uint8_t map_dragon[512];
extern const uint8_t map_lab2[512];
extern const uint8_t map_floors[512];
extern const uint8_t map_fall_ball[512];
extern const uint8_t level_label[32];
extern const uint8_t num_image_1[8];
extern const uint8_t num_image_2[8];
extern const uint8_t num_image_3[8];
extern const uint8_t num_image_4[8];
extern const uint8_t num_image_5[8];
extern const uint8_t num_image_inf[8];

#endif /* MAIN_H */