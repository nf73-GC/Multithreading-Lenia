#ifndef MORTON_H
#define MORTON_H

#include <immintrin.h>
#include <stdint.h>

namespace Morton
{
	uint64_t xy_to_morton(uint32_t x, uint32_t y)
	{
		return _pdep_u32(x, 0x55555555) | _pdep_u32(y, 0xaaaaaaaa);
	}

	void morton_to_xy(uint64_t m, uint32_t* x, uint32_t* y)
	{
		*x = _pext_u64(m, 0x5555555555555555);
		*y = _pext_u64(m, 0xaaaaaaaaaaaaaaaa);
	}
}

#endif