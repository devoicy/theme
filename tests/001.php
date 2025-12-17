<?php
$result = theme_render("Hello {{name}}", ['name' => 'World']);
var_dump($result);
?>
