#include "make_test.h"
#include "../thirdparty/log/log.h"
int main(void)
{
  make_test();
  log_lock();
  return 0;
}