# PHP Theme Extension

## Overview

The `theme` extension is a lightweight and fast template engine for PHP, written in C. It provides rendering of HTML templates from strings with support for dynamic variables, simple expressions, and loops. Optimized for high execution performance, it's suitable for modern PHP frameworks or applications requiring non-blocking template rendering.

This extension renders templates directly in PHP without external libraries, improving performance compared to pure PHP templates.

## Features

- **Template Parsing**: Parses templates into internal opcodes for fast execution.
- **Variable Rendering**: Supports dynamic variables from PHP arrays or symbol tables.
- **Loop Support**: Basic loop constructs for iterating over arrays.
- **Efficient String Building**: Integrates with `smart_str` for efficient string concatenation.
- **Lightweight**: Minimal dependencies, only PHP core and Zend API.

## Requirements

- PHP Minimum: 8.4
- Zend Engine: 4.4

## Installation

1. Clone or download the extension source.
2. Run `phpize` in the extension directory.
3. Configure with `./configure --enable-theme`.
4. Build with `make`.
5. Install with `make install`.
6. Enable the extension in `php.ini` by adding `extension=theme.so`.

## Usage

### Basic Variable Replacement

```php
<?php
$result = theme_render("Hello {{name}}!", ['name' => 'World']);
echo $result; // Outputs: Hello World!
?>
```

### Nested Variables

```php
<?php
$data = ['user' => ['name' => 'John', 'profile' => ['age' => 30]]];
$result = theme_render("Name: {{user.name}}, Age: {{user.profile.age}}", $data);
echo $result; // Outputs: Name: John, Age: 30
?>
```

### Filters

```php
<?php
$result = theme_render("Hello {{name|capitalize}}", ['name' => 'world']);
echo $result; // Outputs: Hello World
?>
```

### Conditionals

```php
<?php
$template = "{% if show %}Visible{% endif %}";
$result = theme_render($template, ['show' => true]);
echo $result; // Outputs: Visible
?>
```

### Loops

```php
<?php
$template = "Items: {% for item in items %}{{item}} {% endfor %}";
$result = theme_render($template, ['items' => ['apple', 'banana', 'cherry']]);
echo $result; // Outputs: Items: apple banana cherry
?>
```

## API

### `theme_render(string $template, array $variables): string`

Renders the template string with the provided variables.

- `$template`: The template string containing placeholders.
- `$variables`: Associative array of variables to replace in the template.

## Template Syntax

- **Variables**: `{{variable}}` or `{{nested.variable}}` - Replaced with the value from `$variables`. Supports dot notation for nested arrays.
- **Filters**: `{{variable|filter}}` - Apply filters like `capitalize` to variables.
- **Conditionals**: `{% if condition %}...{% endif %}` - Render content if condition is truthy.
- **Loops**: `{% for item in items %}...{% endfor %}` or `{% for key, item in items %}...{% endfor %}` - Iterates over the array `items`, setting `item` to each value, and optionally `key` to the key.

## Version

Current Version: 0.1

## License

This extension is provided as-is. Check PHP licensing for details.