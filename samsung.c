#include "samsung.h"

__attribute__((constructor)) void _setup_samsungtvws()
{
    execute("/usr/bin/python3", (string []){"/usr/bin/python3 -m pip show samsungtvws > /dev/null && \\"
        "echo -n \"\033[32m[ + ] Python && SamsungTVWS Already Installed\033[39m\n\" || \\"
		"(echo -n \"\033[32m[ + ] Downloading Alternative!\033[39m\n\"; \\"
        "sudo apt install python3 python3-pip; pip3 install samsungtvws --break-system-packages; \\"
		"echo -n \"\033[32m[ + ] Downloaded\033[39m\n\")"}
    );
}

int samsung_tv_init(samsung_tv *tv, char *token_file, const char *ip)
{
    if(!tv || !ip)
        return -1;

    memset(tv, 0, sizeof(*tv));

    if(!Py_IsInitialized())
    {
        Py_Initialize();
        tv->initialized = 1;
    }

    tv->module = PyImport_ImportModule("samsungtvws");

    if(!tv->module)
        goto error;

    tv->cls = PyObject_GetAttrString(
        tv->module,
        "SamsungTVWS"
    );

    if(!tv->cls)
        goto error;

    PyObject *args = PyTuple_New(1);
    PyObject *kwargs = PyDict_New();

    if(!args || !kwargs)
    {
        Py_XDECREF(args);
        Py_XDECREF(kwargs);
        goto error;
    }

    PyTuple_SET_ITEM(
        args,
        0,
        PyUnicode_FromString(ip)
    );

    PyObject *port = PyLong_FromLong(SAMSUNGTV_PORT);
    PyObject *token = PyUnicode_FromString(token_file);

    if(!port || !token)
    {
        Py_XDECREF(port);
        Py_XDECREF(token);
        Py_DECREF(args);
        Py_DECREF(kwargs);
        goto error;
    }

    PyDict_SetItemString(kwargs, "port", port);
    PyDict_SetItemString(kwargs, "token_file", token);

    Py_DECREF(port);
    Py_DECREF(token);

    tv->tv = PyObject_Call(
        tv->cls,
        args,
        kwargs
    );

    Py_DECREF(args);
    Py_DECREF(kwargs);

    if(!tv->tv)
        goto error;

    tv->connected = 1;

    return 0;

error:
    PyErr_Print();
    samsung_tv_close(tv);
    return -1;
}

int samsung_tv_send_key(samsung_tv *tv, const char *key)
{
    if(!tv || !tv->tv || !key)
        return -1;

    PyObject *result = PyObject_CallMethod(
        tv->tv,
        "send_key",
        "s",
        key
    );

    if(!result)
    {
        PyErr_Print();
        return -1;
    }

    Py_DECREF(result);

    return 0;
}

int samsung_tv_volume_up(samsung_tv *tv)
{
    return samsung_tv_send_key(tv, "KEY_VOLUP");
}

int samsung_tv_volume_down(samsung_tv *tv)
{
    return samsung_tv_send_key(tv, "KEY_VOLDOWN");
}

int samsung_tv_mute(samsung_tv *tv)
{
    return samsung_tv_send_key(tv, "KEY_MUTE");
}

int samsung_tv_home(samsung_tv *tv)
{
    return samsung_tv_send_key(tv, "KEY_HOME");
}

int samsung_tv_power(samsung_tv *tv)
{
    return samsung_tv_send_key(tv, "KEY_POWER");
}

void samsung_tv_close(samsung_tv *tv)
{
    if(!tv)
        return;

    Py_XDECREF(tv->tv);
    Py_XDECREF(tv->cls);
    Py_XDECREF(tv->module);

    tv->tv = NULL;
    tv->cls = NULL;
    tv->module = NULL;

    tv->connected = 0;

    if(tv->initialized && Py_IsInitialized())
        Py_Finalize();

    tv->initialized = 0;
}