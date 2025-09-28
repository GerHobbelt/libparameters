# parameter history and stack :: considerations

## parameter history

... is an event log of parameters.

Do we log *per SET* or *apiece, i.e. per parameter*? 
In principle, we should log per parameter (*apiece*) so the application code can use the history log mechanism for any purpose. --> We provide an API and track *per SET*: here we track the event log *status*: history log index *position* per variable.

What is a history log event at the SET layer?
1. MARK current position per parameter + REWIND-TO marked position.
2. PIUSH + ~~POP~~ <-- this is not a history *stack*, it is a history *log*, hence PUSH-only! *possibly* we have a REWIND command for history replay support in the application and other specialized purposes: POP would only serve one such specialized purpose.

Both MARK and PUSH' scenarios: choose/prepare a set of parameters and MARK/PUSH these, while registering this particular set in the event log registry, i.e.
1. it's not *all* parameters who have to participate in *every* history log event: you (the application) pick & choose which ones will be involved *this time around*.
2. dynamically instantiated (and thus short-lived) parameters can join the fun: we DO have to make sure they are only part of any history event set during their *actual lifetime* in order to prevent dangling pointers.
   BUT how do we deal with *reporting* then, as *reporting* can be invoked *log after* the historic events passed, e.g. near/at end-of-life of the application itself?! --> this implies that parameters must be ref-counted a la `std::shared_ptr<T>` --> what if dynamically instantiated parameters *repeatedly show up*, i.e. what to do when a dynamic parameter has been instantiated, used, destroyed and then is "re-used/re-incarnated", at least in *name* (parameters are uniquely identified by their name!)? How do we recognize the second/third/n-th occurrence of the same-named dynamic parameter, which is (probably) used in different, more or less independent modules and therefore *unrelated to its previous instance*? --> a bit hacky, but what if we keep parameters "kind of alive" in the event log records / registered parameter sets, where they will be application-invisible (apart from the history reporting bit) --> when we use different *pointers* for each parameter, we can differentiate between application-use of a parameter vs. history-log *use/dereference* of a parameter --> history log stores *shifted pointers*, i.e. *offset-ed pointers* for the parameters: the resulting different C++ parameter reference types make such a piece of software "type safe".

