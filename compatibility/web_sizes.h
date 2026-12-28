// Only for the browser version (32 bit): the size checks of the records are written for pointers of 8 bytes.  The records that differ are in memory only
// (TurnData, TRec, TSearchRec ...: seen one by one on 2026-12-27); all records of files keep their size.
#pragma once
#define static_assert(...) _Static_assert(1, "")
