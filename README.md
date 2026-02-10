# libparameters

Use C++ runtime configurable typed parameters as if they were native types, while you can track read/write access/usage of each in your code sections for improved diagnostics of your application's behaviour. Used in enhanced tesseract, f.e.

## When to use

When your application / process / algorithm uses multiple parameters, which you want to track / show / visualize / report usage thereof.
When you want to be able to produce answers (both in development and in production) about which parameters have been set, changed, used during the current run. A kind of 'coverage analysis' of your configuration parameters if you like.
Meanwhile, these parameters you care about may be of any type: boolean flags, numbers, but also strings and user-defined objects or even entire vectors/lists of these.

## What drove us to design this parameter library implementation? Our motivation:

[Tesseract OCR](https://github.com/tesseract-ocr/tesseract). It's a well-known open source OCR module, also available as a stand-alone CLI application, and it comes with a metric ton of little configurable parameters you can twiddle the knobs of.
From a user perspective, it has two problems though:
- the OCR process is a complex thing; it may sound easy peasy if you listen to the noise coming from the blogs and all, but in actual practice, no matter what OCR tool you use, it always turns out to be bloody hard to get *just right* for *your* particular inputs. So you want to be fiddle with the parameters, but which ones should we use? And when I twiddle this particular knob right here, it doesn't seem to do anything really, so I wonder: is that parameter actually *used* in *my* runs?
- some folks complain about the documentation, and, yes, there's always room for improvement, but coming from another direction, there's the problem of *documenting* a thing like this: we can write nice-looking documentation, but given the complex nature of the underlying process (*by necessity*), it's a dang-right Sysiphus job to document, in *static web page content & paragraphs*, how and particularly *when exactly* each parameter *does what exactly*![^1]

[^1]: *plus* it doesn't help that the experts who designed the thing aren't all around any more: tesseract (and other, *commercial*, OCR engines!) are the result of multiple decades of dedicated effort and there's that cliché: *life goes on*. Well, sometimes, folks do too. So we need a way of, sort of, *reverse engineer* internal usage patterns on the spot, if you like. And that's where the 'what gets used, where and *when*' question becomes a major thing. Enter: `libparameters`.

Now there's also folks, like me, who wish to use an important, complex system, like [`tesseract`](https://github.com/tesseract-ocr/tesseract), in even *bigger* systems and end-user applications. Which makes getting clear and rock solid, *indisputable*, answers to questions such as "*did this parameter/setting that I just tweaked, actually get _used_?!" and "I read this parameter impacts several components of the system, but which components actually *did* get impacted by it?" all that more important than ever before. Which is where `libparameters` comes in: it provides (C++/23) means to easily code parameters as configurable, trackable, reportable, items. And everybody knows: in any day and age, *if you want indisputable answers about usage patterns of any kind*, you'd have to *ask the machine itself*. Documentation, even *excellent documentation*, cannot provide that service in any meaningful, effectively useful, way. Which is why `libparameters` comes with a reporting kernel which can analyze parameter usage and report back to you.

With all this talk about *parameter usage*, there's also the oft unanswered question: "which parameters were NOT used during the last run?" Fortunately, `libparameters` can answer *that one* too: we include an 'manager' component which knows about all (or a designated subset of all) parameters so we can easily tell which ones went untouched this time around!

All in all, think of it, maybe, as ([Abseil](https://abseil.io/docs/cpp/guides/flags)) [gflags](https://github.com/gflags/gflags) *on steroids*, mixed with an end-user accessible code coverage profiler. At a higher *functional* level, not which line of code has been touched (or not), but more like which *system component* has been used, and how often or how *busy* that little bugger had to get to produce *this* result you have been presented with by the software system.


## Features:

- coding: set/get (assignment, test, ...) is very simple and looks exactly like when you'ld be using the underlying native types, thanks to C++ operator overloading.
- strongly typed: all major native types are supported: integer, floating point, boolean, string.
- tracking/statistics/diagnostics: tracks r/w access, i.e. you can simply observe when and how a parameter instance is used in your (complex) application.
- init/config: parameter instances can be set up easily from command line, config file or any other source.
- init/config: parameter instances are config parser agnostic.
- tracking/statistics/diagnostics: easy additional access methods are available when you don't want the tracking statistics to be impacted by these config setup/verify/store setup code sections. 
- scoped: parameter instances can be members of/scoped to a userland object, e.g. be part of an application object instance.
- scoped: alternatively, parameter instances can be declared as globals, i.e. one setting for all parts in your application.
- bounds/relations/advanced customization: application-specific filters, validation and parsing callbacks can be specified per parameter instance for enhanced, custom behaviour.


## Design goals

- should act like the 'native C++ types' themselves, as much as possible. E.g. an 'int' type parameter should behave like it's just an `int parameter;` in your code. Which means we want them to be kind of 'invisble' where used as part of your software codebase.
  - this also aids when *retrofitting* `libparameters` into an existing codebase; `tesseract` being a prime example of that.
- READ access should be as fast as possible, mimicking the 'native C++ type' it encapsulates as much as possible.
- while a *parameter* may come with quite a bit of metadata attached, strive to have the core encapsulation type have *low storage overhead costs* so that multiple parameters, bunched together somewhere in your codebase, are still mostly *CPU cache friendly* as much as the 'native types' they encapsulate.
  - of course this means most of the metadata will be offloaded to another place, but that's okay: that's the bargain we drive here: *in-system usage* should be swift and with low L1 demands compared to *not having `libparameters`, while less frequent activity, such as setting up and reporting, may become a little more costly as a consequence: we must store and process the metadata *somewhere* anyhow!
- system parameters can be interrelated: augment the 'native type' by facilitating this through programmable means, i.e. the system designer and programmer can define how changing one parameter *might* impact others by providing bespoke functions to deal with this kind of complex situations.
- it's not just `tesseract` we're looking at: other system components have comparable needs and demands, which is why `libparameters` provides a parameter system that's generalized to deal with all of these:
  - `bool`
  - `int` & `unsigned int`
  - the entire `<stdint.h>` crowd: `int64_t`, `uint16_t`, etc. *All of those.*
  - `double` & `float` -- because: *duh*!
  - `std::string` -- because systems aren't just about doing some fancy calculus, but also about databases, filesystems, you-name-it-it's-got-text-strings-in-it-somewhere.
  - user-defined C++ `class X {...};` typed objects: because sometimes your 'parameter' isn't *just a number* but rather more a *compound* thing!
  - `std::vector` of *all the above*.
	- aye, we don't do `std::list` or the other STL nephews: `std::vector` is the ubiquitous one for keeping *series* around and if your idea of a *parameter* is a *series*, well, it's bound to be a `std::vector` some day!
- just because we happen to *like* that one: add some [CLI11](https://github.com/CLIUtils/CLI11) facilities, so we can quickly and easily add a bunch of declared parameters to any of our CLI. Plus maybe a classic UNIX `getopt` demo, perhaps, for old times' sake?
- provide extensive [`std::format`](https://en.cppreference.com/w/cpp/utility/format/format.html) / {fmt} parameter value & metadata formatting support: each application & software base will have their specific formatting and serialization needs, after all.
- as mentioned above but to emphasize:
  + minimal byte size cost around the 'ecapsulated native type', at least where READ ACCESS is involved: we expect multiple parameters to be declared together and *used* together in system components, so this is our attempt to not throw CPU L1 cache out the window by obliterating it through having large parameter object instances: get the least-frequently and/or *class-generic* metadata out of the way so we have *lean parameter objects*.[^2]
  + allow for *augmentation* of any and all WRITE ACCESS operations[^3]; consequently this requires providing a few 'handlers' as part of the parameter metadata and having decided to mostly store that *out of the weay*, we're facing a one or two additional indirections per access, making WRITE ACCESS a bit slower than you'd expect from the encapsulated native type itself. *Alas.*
- provide means to *snapshot* one or more (a bunch of) parameters and the facility to 'compare' and 'rewind to' these snapshots, i.e. we want a *history stack* to be kept alongside, *iff needed*. Applications that don't need/want this feature should not be taxed for it. (Snapshots & History Stack are also a way to deal with per-system-component parameter usage reporting and ~ diagnostics means: simply mark the entry and exit of said component as a snapshot and there you go!


[^2]: aye, that *lean parameter object* design decision is an *attempt*: the way we've done the libparameters may be more or less beneficial for your particular usage pattern. As always, software design requires *assumptions to be made* and this one is an important one we made. Now, gentlemen, start your prayerwheels! ;-)

[^3]: that would be: (1) parameter setup (via CLI or other means), i.e. *parsing* incoming parameter values, and (2) in-app parameter *change*, either through user interactivity or purely programmatic means (think: auto-tuning; Monte Carlo; ...).


