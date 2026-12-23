#pragma once
#define MAX_ANALOG 255

struct Pin {
  int m_number;
  int m_mode;

  Pin(int _num = -1, int _mod = 0x1)
  : m_number(_num), m_mode(_mod)
  {
    if (m_number >= 0) { pinMode(m_number, m_mode); }
  }
  ~Pin() = default;
};