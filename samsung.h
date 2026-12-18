#pragma once

#ifndef SAMSUNG_H
#define SAMSUNG_H

#include <fsl.h>
#include <string.h>
#include <Python.h>

typedef struct
{
    PyObject *module;
    PyObject *cls;
    PyObject *tv;

    int initialized;
    int connected;
} samsung_tv;

#define SAMSUNGTV_PORT 8002

int samsung_tv_init(samsung_tv *tv, char *token_file,  const char *ip);
int samsung_tv_send_key(samsung_tv *tv, const char *key);
int samsung_tv_volume_up(samsung_tv *tv);
int samsung_tv_volume_down(samsung_tv *tv);
int samsung_tv_mute(samsung_tv *tv);
int samsung_tv_home(samsung_tv *tv);
int samsung_tv_power(samsung_tv *tv);
void samsung_tv_close(samsung_tv *tv);

#endif