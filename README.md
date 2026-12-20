# Win32 pipes and serialisation for IPC

## Intro

Testing dependency-free serialisation/deserialisation strategies across message-based Win32 pipes for inter-process comms. This repo is a spin-off of a project started in my win32-experiments repo.

## Rationale

IPC is essential to certain application architectures, such as privilege separation and broker patterns. Pipes are a natural choice for IPC in this case, as they allow for the sending of arbitrary data and messages between processes. In previous instances where I've had to apply pipes, I used JSON or protobuf as the underlying data interchange format, which required the introduction of third-party dependencies. The aim here is to experiment with serialisation/deserialisation with just Win32 and the standard C++ library, and avoid any third-part dependency.

## Building and using

Visual Studio 2026 with the _Desktop development with C++ workload_ is required. Make sure MSVC AddressSanitizer is enabled in Visual Studio's individual components, as the debug builds are instrumented for memory safety. I use the preview MSVC build tools (installed via the MSVC Build Tools for x64/x86 (Preview) Visual Studio component), but this is just a personal preference of mine that isn't strictly necessary and can be disabled in the project settings if you wish to use the current mainline MSVC build tools. To build and run, open `src/PipeProtocol.slnx` and build/run the `PipeProtocol` project. I strongly recommend using the `Show All Files` setting in Solution Explorer when using Visual Studio so you can see the actual files and their layout on disk.

This is a GUI app, not a console app (mainly because I'm bored of console apps) -- when the app lauches, it'll display a small window with log messages about the pipe tests. The pipe testing is currently done in `PipeProtocol`, but the client end will eventually be moved to the `PipeClient` child process. The core pipe and serialisation components are under [Pipes](https://github.com/yottaawesome/win32-pipes-ipc/tree/main/src/ModernWin32/Ipc/Pipes). The main app runner is [MainApp](https://github.com/yottaawesome/win32-pipes-ipc/blob/main/src/PipeProtocol/Apps/MainApp.ixx), and the actual pipe work is done by [PipeThread](https://github.com/yottaawesome/win32-pipes-ipc/blob/main/src/PipeProtocol/MainApp/PipeThread.ixx), which contains a bunch of tests. The rest of the code is a mini-framework I've developed for Win32 GUI apps.

## Discussion

Win32 provides two pipe types: bytestream and message-based pipes. We're interested in message-based pipes here, as writes/reads are treated as individual units, which means we avoid needing to come up with a framing format to identify the beginning and end of messages. This considerably simplifies our task. We will also stick to serialising and deserialising trivially copyable types, or their collections, which means the arithmetic types and all trivially copyable structs. 

Messages can be thought of as falling in two categories: fixed-length and variable-length. Fixed-length are messages that are always the same byte size. This means that as long as messages are composed of trivially copyable types, such messages can be `memcopy()`d into a buffer for sending and out of a buffer on the receiving end (so long as endianness is not affected). This is the trivial case.

The case of variable-length messages is slightly more complicated. The same message type may not have the same size across different instances. An example would be a message with a string in it: the string will likely vary in length, hence the message itself will also vary in length. This situation arises not just from simple variable-length fields, but also variable-length ranges of variable-length elements, such as a vector of strings. Strategies for dealing with variable-length messages vary (pun not intended). One possible approach, if you have messages with only one variable-length field, is to put all the fixed portions at the start of the message, and leave the variable portion for the end. Identifying the variable portion is then trivial. This approach obviously doesn't work for messages with multiple variable-length fields.

Another strategy is having some kind of delimiter. C-strings are terminated by a null character `\0`, and this could feasibly be used for automatically determining the length of a string in a message. However, care needs to be taken not to overrun the buffer in cases of malformed messages. This also doesn't work for variable-length fields of other types, such as a range of numbers where any number can be legally present.

A further strategy is the use of a length specifier. In this case, each variable length field is accompanied by a length field, such as a four-byte unsigned value. These length fields can be grouped, or appear directly before the variable-length field as a prefix. During serialisation, the size of the variable is written out, and then read back on the receiving end. The vector or string (or other contiguous storage) can then be resized and the data `memcopy()`'d in. This strategy works well, but the deserialising end needs to take care to account for the underlying elements' size when copying the bytes (e.g. `wchar_t` is 2 bytes, but `char` is 1 byte). This is the strategy I've chosen to experiment with in this repo.

## TODO

Split the client-end of the pipe into a separate low-privilege process.

## AI usage

The majority of the code here is hand-rolled, either for this repo or adapted from other repos. The main exceptions are the window layout components under [WindowLayout](https://github.com/yottaawesome/win32-pipes-ipc/tree/main/src/PipeProtocol/WindowLayout), which were almost exclusively AI generated for another repo. These have proven useful enough now that I've been incorporating them into other projects, as they allow me to specify responsive and resizable DPI-aware layouts for GUI windows.
