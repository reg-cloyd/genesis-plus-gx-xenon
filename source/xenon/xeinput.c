#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#include "osd.h"
#include "xesys.h"
#include "xeinput.h"

void osd_call(int i); /* g_genplus.cpp */

static struct controller_data_s ctrl[MAX_INPUTS];
static struct controller_data_s old_ctrl[MAX_INPUTS];

void SYSInputReset() {
    memset(ctrl, 0, MAX_INPUTS * sizeof (struct controller_data_s));
    memset(old_ctrl, 0, MAX_INPUTS * sizeof (struct controller_data_s));
}

void SYSInputUpdate() {

    usb_do_poll();
    int dev = 0;
    int joynum = 0; /* physical Xbox 360 controller */

    /* input.dev[] has gaps (player 2 is usually at index 4),
       so device slots and physical controllers are counted separately */
    for (dev = 0; dev < MAX_DEVICES; dev++) {

        /* reset input */
        input.pad[dev] = 0;

        if (input.dev[dev] == NO_DEVICE || joynum >= 4)
            continue;

        get_controller_data(&ctrl[joynum], joynum);

        /*
                if(ctrl[joynum].logo){
                    if(old_ctrl[joynum].back != ctrl[joynum].back){
                        SYSSaveState();
                    }
                    if(old_ctrl[joynum].start != ctrl[joynum].start){
                        SYSLoadState();
                    }
                    if(old_ctrl[joynum].up != ctrl[joynum].up){
                        SYSSelectStates(SYSGetStatesNumber()+1);
                    }
                    if(old_ctrl[joynum].down != ctrl[joynum].down){
                        SYSSelectStates(SYSGetStatesNumber()-1);
                    }
                    if(ctrl[joynum].lb && ctrl[joynum].rb ){
                        system_init();
                        system_reset();
                    }
                }
                else
         */
        // ask to leave
        if ((old_ctrl[joynum].logo == 1) && (ctrl[joynum].logo == 0)) {
            osd_call(-1);
        }

        {
            switch (input.dev[dev]) {
                case DEVICE_PAD3B:
                {
                    if (ctrl[joynum].x) input.pad[dev] |= INPUT_A;
                    if (ctrl[joynum].a) input.pad[dev] |= INPUT_B;
                    if (ctrl[joynum].b) input.pad[dev] |= INPUT_C;

                    if (ctrl[joynum].start) input.pad[dev] |= INPUT_START;
                    if (ctrl[joynum].back) input.pad[dev] |= INPUT_MODE;
                    if (ctrl[joynum].up) input.pad[dev] |= INPUT_UP;
                    else
                        if (ctrl[joynum].down) input.pad[dev] |= INPUT_DOWN;
                    if (ctrl[joynum].left) input.pad[dev] |= INPUT_LEFT;
                    else
                        if (ctrl[joynum].right) input.pad[dev] |= INPUT_RIGHT;
                    break;
                }
                case DEVICE_PAD2B:
                {
                    if (ctrl[joynum].a) input.pad[dev] |= INPUT_A;
                    if (ctrl[joynum].b) input.pad[dev] |= INPUT_B;
                    if (ctrl[joynum].start) input.pad[dev] |= INPUT_START;
                    if (ctrl[joynum].back) input.pad[dev] |= INPUT_MODE;
                    if (ctrl[joynum].up) input.pad[dev] |= INPUT_UP;
                    else
                        if (ctrl[joynum].down) input.pad[dev] |= INPUT_DOWN;
                    if (ctrl[joynum].left) input.pad[dev] |= INPUT_LEFT;
                    else
                        if (ctrl[joynum].right) input.pad[dev] |= INPUT_RIGHT;
                    break;
                }
                case DEVICE_PAD6B:
                {
                    if (ctrl[joynum].a) input.pad[dev] |= INPUT_A;
                    if (ctrl[joynum].b) input.pad[dev] |= INPUT_B;
                    if (ctrl[joynum].rb) input.pad[dev] |= INPUT_C;
                    if (ctrl[joynum].start) input.pad[dev] |= INPUT_START;
                    if (ctrl[joynum].x) input.pad[dev] |= INPUT_X;
                    if (ctrl[joynum].y) input.pad[dev] |= INPUT_Y;
                    if (ctrl[joynum].lb) input.pad[dev] |= INPUT_Z;
                    if (ctrl[joynum].back) input.pad[dev] |= INPUT_MODE;

                    if (ctrl[joynum].up) input.pad[dev] |= INPUT_UP;
                    else
                        if (ctrl[joynum].down) input.pad[dev] |= INPUT_DOWN;
                    if (ctrl[joynum].left) input.pad[dev] |= INPUT_LEFT;
                    else
                        if (ctrl[joynum].right) input.pad[dev] |= INPUT_RIGHT;
                    break;
                }
                default:
                    break;
            }
        }
        old_ctrl[joynum] = ctrl[joynum];
        joynum++;
    }
}
