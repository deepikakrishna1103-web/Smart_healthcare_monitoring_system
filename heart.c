//heart.c

#include "header.h"

#define IR_FINGER_MIN 50000UL
#define MIN_INTERVAL 30
#define MAX_INTERVAL 150

static u32 dc_level = 0;
static u32 amplitude = 0;
static u32 sample_count = 0;
static u32 last_beat_sample = 0;

static s32 previous_ac = 0;

static u8 bpm = 0;
static u8 initialized = 0;
static u8 beat_detected = 0;

void heart_init(void)
{
    dc_level = 0;
    amplitude = 0;
    sample_count = 0;
    last_beat_sample = 0;

    previous_ac = 0;

    bpm = 0;
    initialized = 0;
    beat_detected = 0;
}

void heart_process(u32 ir)
{
    s32 ac;
    s32 difference;
    u32 abs_ac;
    u32 threshold;
    u32 interval;

    // Check whether finger is detected
    if(ir < IR_FINGER_MIN)
    {
        heart_init();
        return;
    }

    if(initialized == 0)
    {
        dc_level = ir;
        initialized = 1;
        return;
    }

    sample_count++;

    // Remove DC component
    difference = (s32)ir - (s32)dc_level;
    dc_level = (u32)((s32)dc_level + difference / 16);

    // Calculate AC component
    ac = (s32)ir - (s32)dc_level;

    if(ac < 0)
        abs_ac = (u32)(-ac);
    else
        abs_ac = (u32)ac;

    // Track signal amplitude
    difference = (s32)abs_ac - (s32)amplitude;
    amplitude = (u32)((s32)amplitude + difference / 8);

    threshold = amplitude / 2;

    // Detect rising pulse
    if(amplitude > 100 &&
       ac > (s32)threshold &&
       previous_ac <= (s32)threshold)
    {
        if(beat_detected == 0)
        {
            last_beat_sample = sample_count;
            beat_detected = 1;
        }
        else
        {
            interval = sample_count - last_beat_sample;

            if(interval >= MIN_INTERVAL &&
               interval <= MAX_INTERVAL)
            {
                bpm = 6000 / interval;
                last_beat_sample = sample_count;
            }
            else if(interval > MAX_INTERVAL)
            {
                bpm = 0;
                last_beat_sample = sample_count;
            }
        }
    }

    previous_ac = ac;

    // Reset BPM if no pulse is detected for 2 seconds
    if(beat_detected &&
       (sample_count - last_beat_sample) > 200)
    {
        bpm = 0;
        beat_detected = 0;
    }
}

u8 heart_get_bpm(void)
{
    return bpm;
}