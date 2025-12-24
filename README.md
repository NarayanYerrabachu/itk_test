# Simple ITK Program for Siemens Teamcenter

A basic example program demonstrating Teamcenter ITK (Integration Toolkit) usage.

## Overview

This program demonstrates fundamental ITK operations:
- **Login**: Authenticate to Teamcenter
- **Query**: Search for items in the database
- **Display**: Show item properties (ID, Type, Name)
- **Logout**: Clean disconnection

## Prerequisites

### Software Requirements
- Siemens Teamcenter (tested with 10.x+)
- GCC compiler
- Make utility

### Environment Setup
```bash
export TC_ROOT=/opt/siemens/tcroot
export TC_DATA=/opt/siemens/tcdata
export LD_LIBRARY_PATH=$TC_ROOT/lib:$LD_LIBRARY_PATH
```

## Building

```bash
make
```

To clean build artifacts:
```bash
make clean
```

## Usage

```bash
./simple_itk <username> <password> <group>
```

### Example
```bash
./simple_itk infodba infodba dba
```

### Parameters
- `username`: Teamcenter user login
- `password`: User password
- `group`: User group (e.g., dba, Engineering)

## Program Flow

1. **Initialization**: Connects to Teamcenter using provided credentials
2. **Authentication**: Validates user and establishes session
3. **Query Execution**: Searches for all items of type "Item"
4. **Result Display**: Shows first 10 items with their properties
5. **Cleanup**: Logs out and frees resources

## Output Example

```
===========================================
Simple ITK Program for Teamcenter
===========================================

Initializing ITK...
✓ ITK initialized successfully

Logged in as: Administrator

Querying items in database...
Found 42 items

Displaying first 10 items:
Item ID                                  Type                 Name
================================================================================
000001                                   Item                 Sample Part
000002                                   Item                 Assembly A1
...

===========================================
Program completed successfully
===========================================
```

## Code Structure

### Key ITK Functions Used

- `ITK_init_module()`: Initialize ITK and login
- `SA_ask_current_user()`: Get current user information
- `ITEM_find_items_by_key_attributes()`: Query items by attributes
- `ITEM_ask_id2()`: Get item ID
- `ITEM_ask_name2()`: Get item name
- `AOM_ask_value_string()`: Get object properties
- `ITK_exit_module()`: Logout and cleanup

### Error Handling

The program uses the `ITK_CALL` macro for consistent error handling:
```c
#define ITK_CALL(x) { \
    int ifail = (x); \
    if (ifail != ITK_ok) { \
        char *error_msg = NULL; \
        EMH_ask_error_text(ifail, &error_msg); \
        printf("ERROR: %s\n", error_msg); \
        if (error_msg) MEM_free(error_msg); \
        return ifail; \
    } \
}
```

## Troubleshooting

### Common Issues

**"Cannot find ITK headers"**
- Verify `TC_ROOT` environment variable is set correctly
- Check that `$TC_ROOT/include` directory exists

**"Cannot find ITK libraries"**
- Verify `TC_ROOT` environment variable
- Add `$TC_ROOT/lib` to `LD_LIBRARY_PATH`
- Check library files exist: `ls $TC_ROOT/lib/libtc*`

**"Login failed"**
- Verify username/password/group are correct
- Check Teamcenter server is running
- Verify TC_DATA points to correct environment

**"Compilation errors"**
- Ensure GCC version is compatible with your Teamcenter version
- Check that all required ITK development files are installed

## Extending This Program

This basic example can be extended to:
- Create new items (`ITEM_create_item()`)
- Modify item properties (`AOM_set_value_*()`)
- Perform advanced queries (POM queries)
- Work with BOM structures (`BOM_*()` functions)
- Handle revisions (`ITEM_*_rev()` functions)
- Manage workflows (`EPM_*()` functions)

## References

- Siemens Teamcenter ITK Programmer's Guide
- ITK API Reference Documentation
- Teamcenter Community Forums

## License

This is example code for educational purposes.
