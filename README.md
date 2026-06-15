# hardware-license-keygen-cpp

A console tool that derives a license key from a machine hardware identifier. It reads the system UUID, converts it into a byte array, computes a per byte offset against a fixed target signature to build the key, validates that key, then writes it to a file.

**Written:** January 2023  
**Language:** C++ (MSVC)

## Notes

- Only the UUID fetching is Windows specific, since it runs the `wmic` command through `_popen`. The key generation, validation, and file output are standard C++ and not bound to any platform.
- The 16 byte target signature is zeroed out in this archived version, so generated keys will not match any real product.
- The generated key is written to a file named `key.kanye` in the working directory.
