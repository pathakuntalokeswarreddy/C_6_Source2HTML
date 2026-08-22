# Source2HTML

**Source2HTML** is a C-based source code to HTML converter that reads a C source file and generates a formatted HTML file with syntax highlighting and line numbers.

The project uses a **state machine-based parser** to read the C source code character by character. Based on the current character and parser state, it identifies different elements such as keywords, numbers, strings, characters, comments, preprocessor directives, and header files, and converts them into corresponding HTML elements.

## Features

* Converts C source code into an HTML document
* Processes the source file character by character
* Uses a state machine to identify different types of C tokens
* Highlights C data type and control keywords
* Highlights numbers and numeric constants
* Highlights string and character literals
* Highlights single-line and multi-line comments
* Highlights preprocessor directives
* Handles header files separately
* Adds line numbers to the generated HTML file
* Converts special HTML characters such as `<` and `>` to HTML-safe representations
* Validates command-line arguments before processing
* Uses modular C files for better code organization

## How It Works

The program follows these main steps:

```text
C Source File
      |
Command Line Argument Validation
      |
Open Input and Output Files
      |
Initialize HTML Document
      |
Read C Source Character by Character
      |
State Machine Parser
      |
      +----> Keywords
      |
      +----> Numbers
      |
      +----> Strings
      |
      +----> Characters
      |
      +----> Comments
      |
      +----> Preprocessor Directives
      |
      +----> Header Files
      |
Generate HTML with Syntax Highlighting
      |
Close HTML Document
      |
Generated .html File
```

The parser maintains different states such as **STATE_IDLE, STATE_WORD, STATE_NUMBER, STATE_STRING, STATE_CHARACTER, STATE_SINGLE_COMMENT, STATE_MULTI_COMMENT, STATE_PREPROCESSOR, and STATE_HEADER**.

The parser transitions between these states depending on the character currently being processed. For example, when the parser encounters `//` it enters the single-line comment state, while `/*` changes the parser to the multi-line comment state.

## Keyword Handling

The project maintains separate keyword lists for:

### Data Type Keywords

```text
char
short
int
long
float
double
signed
unsigned
void
```

### Control Keywords

```text
auto
break
case
const
continue
default
do
else
enum
extern
for
goto
if
register
return
sizeof
static
struct
switch
typedef
union
volatile
while
```

The keyword module checks the parsed word against these lists and returns the corresponding keyword type.

## Project Structure

```text
C_6_Source2HTML/
├── input.c
│
├── main.c
├── header.h
│
├── evaluation.c
│
├── s_html.c
├── s_html.h
│
├── parcer.c
│
├── html.c
├── html.h
│
├── keyword.c
├── keyword.h
│
├── source2html.out
├── makefile
│
└── output.html
```

### File Description

| File           | Purpose                                                       |
| -------------- | ------------------------------------------------------------- |
| `header.h`     | Parser states, structures, constants, and common declarations |
| `main.c`       | Controls the overall program flow                             |
| `evaluation.c` | Validates command-line arguments and opens files              |
| `s_html.h`     | Source-to-HTML parser declarations                            |
| `s_html.c`     | Main state-machine based source-code parsing logic            |
| `parcer.c`     | Implements individual parser state handling functions         |
| `html.h`       | HTML-related function declarations                            |
| `html.c`       | Generates HTML structure and formatting                       |
| `keyword.h`    | Keyword-related declarations                                  |
| `keyword.c`    | Identifies C data type and control keywords                   |
| `makefile`     | Automates compilation and linking                             |

The repository follows a modular design where the parsing, keyword identification, HTML generation, and input validation responsibilities are separated into different source files.

## Requirements

* GCC compiler
* Make
* Linux / Unix-like environment
* Basic C development environment

## Compilation

Clone the repository:

```bash
git clone https://github.com/pathakuntalokeswarreddy/C_6_Source2HTML.git
```

Move into the project directory:

```bash
cd C_6_Source2HTML
```

Compile the project using the provided Makefile:

```bash
make
```

The Makefile compiles the C source files into object files and links them to generate the `source2html.out` executable.

To remove generated object files and the executable:

```bash
make clean
```

## Usage

The program expects two command-line arguments:

```bash
./source2html.out input_file.c output_file.html
```

### Example

```bash
./source2html.out sample.c output.html
```

The program validates that the input file has a `.c` extension and the output file has a `.html` extension before processing.

After successful execution:

```text
HTML Generated Successfully
```

The generated HTML file can then be opened in any web browser.

## Example

### Input: `sample.c`

```c
#include <stdio.h>

int main()
{
    // Display message
    printf("Hello World\n");

    return 0;
}
```

### Command

```bash
./source2html.out sample.c output.html
```

### Output

The generated `output.html` displays the source code with:

* Line numbers
* Syntax highlighting
* Highlighted keywords
* Highlighted strings
* Highlighted comments
* Highlighted preprocessor directives
* Proper HTML escaping

## State Machine Approach

One of the important concepts implemented in this project is a **finite state machine**.

Instead of treating the entire source code as plain text, the parser maintains a current state and decides what to do based on the character being read.

For example:

```text
STATE_IDLE
    |
    +-- Alphabet / '_' ------> STATE_WORD
    |
    +-- Digit ---------------> STATE_NUMBER
    |
    +-- '"' -----------------> STATE_STRING
    |
    +-- '\'' ----------------> STATE_CHARACTER
    |
    +-- '//' ----------------> STATE_SINGLE_COMMENT
    |
    +-- '/*' ----------------> STATE_MULTI_COMMENT
    |
    +-- '#' -----------------> STATE_PREPROCESSOR
```

This approach makes it easier to recognize and process different elements of C source code. The main parser continuously reads characters and invokes the appropriate state-handling function.

## Concepts Learned

This project helped in understanding and applying:

* C Programming
* HTML Generation
* Finite State Machines
* Lexical Parsing Concepts
* Syntax Highlighting
* File Handling
* Command Line Arguments
* Modular Programming
* Structures and Enumerations
* Pointers
* String Handling
* Character Processing
* Makefile and Compilation
* Multi-file C Projects
* Error Handling

## Future Improvements

Possible enhancements include:

* Support for additional C keywords and storage classes
* Better handling of escape sequences
* Better handling of different identifiers like variables and function names
* Improved numeric constant recognition
* Support for more complex preprocessor directives
* Configurable HTML themes
* Support for additional programming languages
* Improved error reporting
* Automatic HTML template customization

## Author

**Lokeswar Reddy Pathakunta**

GitHub: [@pathakuntalokeswarreddy](https://github.com/pathakuntalokeswarreddy)

---

⭐ If you find this project useful, feel free to explore the repository and provide feedback.
