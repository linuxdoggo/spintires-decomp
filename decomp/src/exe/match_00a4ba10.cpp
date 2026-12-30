#include "decomp_macros.h"

// Field meanings and 32-bit signed integer types are inferred from usage.
// Unsigned intermediates reproduce the instruction-level wrapping arithmetic.
struct RangePositionState
{
    unsigned char reserved_0x00[0x94];
    int m_position;   // 0x94
    int m_step;       // 0x98
    int m_minimum;    // 0x9c
    int m_maximum;    // 0xa0

    void clampPosition();
};

DECOMP_OFFSET_ASSERT(RangePositionState, m_position, 0x94);
DECOMP_OFFSET_ASSERT(RangePositionState, m_step, 0x98);
DECOMP_OFFSET_ASSERT(RangePositionState, m_minimum, 0x9c);
DECOMP_OFFSET_ASSERT(RangePositionState, m_maximum, 0xa0);

// FUNCTION: SpinTires.exe 0x00a4ba10 ?clampPosition@RangePositionState@@QAEXXZ size=67
void RangePositionState::clampPosition()
{
    if (m_position < m_minimum ||
        static_cast<int>(static_cast<unsigned int>(m_maximum) -
                         static_cast<unsigned int>(m_minimum)) <= m_step)
    {
        m_position = m_minimum;
        return;
    }

    if (static_cast<int>(static_cast<unsigned int>(m_position) +
                         static_cast<unsigned int>(m_step)) > m_maximum)
    {
        m_position = static_cast<int>(static_cast<unsigned int>(m_maximum) -
                                      static_cast<unsigned int>(m_step));
    }
}
