# ft_printf - 42 School

### 🏆 Score: **125/100**

## 📚 About the Project

**ft_printf** is a custom implementation of the standard C `printf` function, compiled into the static library `libftprintf.a`. The goal of the project is to learn how formatted output works in C and to practice using variadic functions, pointers and string manipulation

### 🔧 Features

1. **Conversions**: Supports `%c`, `%s`, `%p`, `%d`, `%i`, `%u`, `%x`, `%X` and `%%`
2. **Bonus Flags**: Supports the flags `-`, `0`, `.`, `#`, `+` and space, together with field width and precision
3. **Error Handling**: Write and malloc errors are tracked, and the function returns `-1` on failure, just like the original `printf`
4. **Reduced System Calls (Bonus)**: Padding and width are buffered before printing instead of writing character by character

### 🧠 My Approach

1. **Variadic Functions**: Arguments are read with `va_list`, `va_start`, `va_arg` and `va_end`
2. **Parsing into a Struct**: Each format specifier is parsed into a single structure that stores its flags, width and precision
3. **Function Pointers**: The conversion character selects the matching prep function through a function pointer
4. **Building the Output**: The output string is built dynamically and then printed together with its padding

### 📚 What I Learned

- **Variadic Functions in C**: Handling a variable number of arguments of different types
- **Rebuilding Original Behaviour**: Studying the exact behaviour of `printf`, including its edge cases, and reconstructing it from scratch

## 🚀 Usage

### 1️⃣ Clone the Repository

```bash
git clone https://github.com/t-ecker/42-ft_printf.git
cd 42-ft_printf
```

### 2️⃣ Compile the Library

```bash
make        # mandatory part
make bonus  # with bonus flags
```

### 3️⃣ Use it in Your Code

Include the header in your C file:

```c
#include "ft_printf.h"

int main(void)
{
	ft_printf("Hello %s, you are %d years old!\n", "Tom", 20);
	return (0);
}
```

Then compile it together with the library:

```bash
cc -Wall -Werror -Wextra -I includes main.c libftprintf.a
```

## 🏁 Conclusion

**ft_printf** is an introduction to variadic functions in C. It shows how much logic hides behind a function that is used every day, and the library can be reused in later projects
