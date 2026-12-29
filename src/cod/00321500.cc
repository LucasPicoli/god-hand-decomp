/* ee-2.9-991111 matched TU. */
// Functions for Exception Support for -*- C++ -*-
// Copyright (C) 1994, 95-97, 1998 Free Software Foundation

// This file is part of GNU CC.

// GNU CC is free software; you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation; either version 2, or (at your option)
// any later version.

// GNU CC is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.

// You should have received a copy of the GNU General Public License
// along with GNU CC; see the file COPYING.  If not, write to
// the Free Software Foundation, 59 Temple Place - Suite 330,
// Boston, MA 02111-1307, USA. 

// As a special exception, if you link this library with other files,
// some of which are compiled with GCC, to produce an executable,
// this library does not by itself cause the resulting executable
// to be covered by the GNU General Public License.
// This exception does not however invalidate any other reasons why
// the executable file might be covered by the GNU General Public License.

/* __check_eh_spec, __throw_bad_cast and __throw_bad_typeid from EGCS gcc/cp/exception.cc as of
 * gcc-mirror e6cfb550ab17 (1998-12-08), lines 280, 319 and 325. */
#include "godhand/eh.h"
#include "godhand/exception.h"
#include "godhand/typeinfo.h"

#define CP_EH_INFO (*__get_eh_info ())

extern "C" void __check_eh_spec (int, const void **)
    __attribute__((section(".text.__check_eh_spec")));
extern "C" void __throw_bad_cast (void)
    __attribute__((section(".text.__throw_bad_cast")));
extern "C" void __throw_bad_typeid (void)
    __attribute__((section(".text.__throw_bad_typeid")));

extern "C" void
__check_eh_spec (int n, const void **spec)
{
  cp_eh_info *p = CP_EH_INFO;

  for (int i = 0; i < n; ++i)
    {
      if (__throw_type_match_rtti (spec[i], p->type, p->value))
	throw;
    }

  try
    {
      std::unexpected ();
    }
  catch (...)
    {
      // __exception_info is an artificial var pushed into each catch block.
      if (p != __exception_info)
	{
	  p = __exception_info;
	  for (int i = 0; i < n; ++i)
	    {
	      if (__throw_type_match_rtti (spec[i], p->type, p->value))
		throw;
	    }
	}

      const std::type_info &bad_exc = typeid (std::bad_exception);
      for (int i = 0; i < n; ++i)
	{
	  if (__throw_type_match_rtti (spec[i], &bad_exc, p->value))
	    throw std::bad_exception ();
	}

      std::terminate ();
    }
}

extern "C" void
__throw_bad_cast (void)
{
  throw std::bad_cast ();
}

extern "C" void
__throw_bad_typeid (void)
{
  throw std::bad_typeid ();
}
