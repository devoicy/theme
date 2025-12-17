<?php
$template = "Items: {% for item in items %}{{item}} {% endfor %}";
$result = theme_render($template, ['items' => ['a', 'b', 'c']]);
var_dump($result);
?>
