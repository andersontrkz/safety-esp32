#include "Storage.h"

Storage::Storage() : _code("") {}

bool Storage::hasCode() {
  return _code.length() > 0;
}

void Storage::setCode(const String& code) {
  _code = code;
}

String Storage::getCode() {
  return _code;
}

void Storage::clearCode() {
  _code = "";
}
