
                       Portable UnMAR version


   1. General

   This package includes freeware Unmar C++ source and makefile for
   several Unix compilers.

   Unmar source is subset of MAR and generated from MAR source automatically,
   by a small program removing blocks like '#ifndef UNMAR ... #endif'.
   Such method is not perfect and you may find some MAR related stuff
   unnecessary in Unmar, especially in header files.

   If you wish to port Unmar to a new platform, you may need to edit
   '#define LITTLE_ENDIAN' in os.hpp and data type definitions
   in martypes.hpp.

   if computer architecture does not allow not aligned data access,
   you need to undefine ALLOW_NOT_ALIGNED_INT and define
   STRICT_ALIGNMENT_REQUIRED in os.h.

   UnMAR.vcproj and UnMARDll.vcproj are projects for Microsoft Visual C++.
   UnMARDll.vcproj lets to build unmar.dll library.


   2. Unmar binaries

   If you compiled Unmar for OS, which is not present in "Downloads"
   and "MAR extras" on www.marlab.com, we will appreciate if you send
   us the compiled executable to place it to our site.


   3. Acknowledgements

   This source includes parts of code written by other authors.
   Please see acknow.txt file for details.


   4. Legal stuff

   Unmar source may be used in any software to handle MAR archives
   without limitations free of charge, but cannot be used to re-create
   the MAR compression algorithm, which is proprietary. Distribution
   of modified Unmar source in separate form or as a part of other
   software is permitted, provided that it is clearly stated in
   the documentation and source comments that the code may not be used
   to develop a MAR (WinMAR) compatible archiver.

   More detailed license text is available in license.txt.
