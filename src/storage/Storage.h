#ifndef STORAGE_H
#define STORAGE_H

#include <Arduino.h>

class Storage {
    public:
        Storage();

        bool hasCode();
        void setCode(const String& code);
        String getCode();
        void clearCode();

    private:
        String _code;
};

#endif
