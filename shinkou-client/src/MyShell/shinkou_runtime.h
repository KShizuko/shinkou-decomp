#pragma once

void ShinkouRuntimeInit();

int ShinkouAtoi(const char* psz);

inline int ShinkouFtol(double d) { return (int)(__int64)d; }
