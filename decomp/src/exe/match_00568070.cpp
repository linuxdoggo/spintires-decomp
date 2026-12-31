/*
Adapted from Microsoft DirectX-SDK-Samples, C++/DXUT/Core/DXUTmisc.h.

MIT License

    Copyright (c) Microsoft Corporation.

    Permission is hereby granted, free of charge, to any person obtaining a copy
    of this software and associated documentation files (the "Software"), to deal
    in the Software without restriction, including without limitation the rights
    to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
    copies of the Software, and to permit persons to whom the Software is
    furnished to do so, subject to the following conditions:

    The above copyright notice and this permission notice shall be included in all
    copies or substantial portions of the Software.

    THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
    IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
    FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
    AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
    LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
    OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
    SOFTWARE
*/
#include "decomp_macros.h"

// DXUT 32-bit array layout, corroborated by the growth path at 0x00568830.
class CGrowableArrayUInt {
public:
    bool Contains(const unsigned int& value);
    int IndexOf(const unsigned int& value)
    {
        return (m_nSize > 0) ? IndexOf(value, 0, m_nSize) : -1;
    }
    int IndexOf(const unsigned int& value, int iStart, int nNumElements);

    unsigned int* m_pData;
    int m_nSize;
    int m_nMaxSize;
};

DECOMP_OFFSET_ASSERT(CGrowableArrayUInt, m_pData, 0x00);
DECOMP_OFFSET_ASSERT(CGrowableArrayUInt, m_nSize, 0x04);
DECOMP_OFFSET_ASSERT(CGrowableArrayUInt, m_nMaxSize, 0x08);
DECOMP_SIZE_ASSERT(CGrowableArrayUInt, 0x0C);

inline int CGrowableArrayUInt::IndexOf(const unsigned int& value, int iStart, int nNumElements)
{
    // Validate the span without adding until the resulting end is in bounds.
    if (iStart < 0 ||
        iStart >= m_nSize ||
        nNumElements < 0 ||
        nNumElements > m_nSize - iStart )
    {
        return -1;
    }

    // Search
    const int end = iStart + nNumElements;
    for (int i = iStart; i < end; ++i)
    {
        if (value == m_pData[i])
            return i;
    }

    // Not found
    return -1;
}

// FUNCTION: SpinTires.exe 0x00568070 ?Contains@CGrowableArrayUInt@@QAE_NABI@Z size=61
bool CGrowableArrayUInt::Contains(const unsigned int& value)
{
    return (-1 != IndexOf(value));
}
