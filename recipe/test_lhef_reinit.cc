// Regression test: initialise twice from a Les Houches Event File with a
// UserHooks object set, then generate events.
#include "Pythia8/Pythia.h"
using namespace Pythia8;
// UserHooks has a protected constructor.
class NoOpHooks : public UserHooks {};
int main() {
  Pythia pythia;
  pythia.readString("Beams:frameType = 4");
  pythia.readString("Beams:LHEF = ttbar.lhe");
  pythia.readString("Print:quiet = on");
  pythia.setUserHooksPtr(make_shared<NoOpHooks>());
  for (int iInit = 0; iInit < 2; ++iInit)
    if (!pythia.init()) return 1;
  int nAccepted = 0;
  for (int iEvent = 0; iEvent < 20; ++iEvent)
    if (pythia.next()) ++nAccepted;
  cout << "accepted " << nAccepted << " of 20 events" << endl;
  return nAccepted > 0 ? 0 : 1;
}
