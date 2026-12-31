#include "myriad.h"
#include "MyrEntrypoint.h"
#include "TestGameECS.h"

Myriad::MyrApplication *Myriad::CreateApplication()
{
  return new TestGameECS();
}
