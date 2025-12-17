--TEST--
theme_render basic variable replacement
--FILE--
<?php
$result = theme_render("Hello {{name}}", ['name' => 'World']);
var_dump($result);
?>
--EXPECT--
string(11) "Hello World"