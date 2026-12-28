# Smarter macros

[Guide](README.md) · [Getting started](getting-started.md) · [Editing steps](steps.md) · **Smarter macros** ·
[Options](options.md) · [Reference](reference.md) · [Linux](linux.md)

## Finding things on the screen

<img src="../.github/readme/dialog-find_image.png" alt="The Click Image editor: the picture to find, where to look, tolerance, what to do, how long to wait" width="420" align="right">

**Pictures:** Find Image, Click Image, Wait for Image. **Capture From Screen…** shows a still picture of your screens;
drag a box around a button or an icon. When playing, the step looks for that picture (in an area, or everywhere), can
wait for it, and moves to it or clicks it wherever it is now.

**Text:** Find Text, Click Text, Wait for Text, Read Text From Screen. These read the screen with Windows' own text
recognition: click a word or phrase, wait until it appears, or keep everything an area shows in a variable.

<br clear="right">

**Straight from a recording:** with **Find Clicked Buttons by Picture** on (Recording card), each recorded click also
keeps a small picture of what it landed on, and when playing it clicks that picture wherever it is.

**Windows and files:** **Move / Resize Window** puts a program's window at a position and size, or maximizes, minimizes
or restores it. **Save Screenshot** saves the screen or an area as a PNG file.

## Variables

![The Add menu, with Variables and Conditions open: Set Variable, If, Else, End If, Read Text From Screen, Ask AI](../.github/readme/menu-add-logic.png)

- **Set Variable** gives a name a value: a number, `"some text"`, or a calculation such as `count + 1`, `random(1, 10)`
  or `item("red, green, blue", round)` (the next item each time the macro repeats).
- In any text a step types or shows, **`{name}`** puts in a variable's value and **`{=expression}`** a calculation, for
  example `Order {=count * 10}`.
- **Ask for Text** asks a question while playing and keeps the answer.
- **Wait** can wait a random time between two values.

## Conditions and groups

![A macro with a Log In group, a Read Text step, an If with an Ask AI step inside and an Else, and a folded Report group](../.github/readme/list-logic.png)

- **If … Else … End If** plays steps only when a condition is true: `count < 10`, `answer = "yes"`, `found` (after a Find
  step), `contains(status, "Paid")`.
- **Go To** can take a condition too, which makes a loop that ends.
- **Groups:** select steps and press **Ctrl+G** to give them a name. Click a group's arrow (or press ← / →) to fold it
  away; a disabled group skips all its steps.

## Everything a value or a condition can use

Numbers (`2.5`), text in quotes, variables, `true` and `false`. `+ - * / %` calculate; `+` also joins text and `&` always
joins. Comparisons: `=` (or `==`), `!=` (or `<>`), `<`, `<=`, `>`, `>=` (text is compared without regard to case),
combined with `and`, `or`, `not`. Ready-made variables: `round` (which time through the macro), `found`, `found_x`,
`found_y` (after Find Image or Find Text).

| Function | Gives |
|---|---|
| `random(1, 10)`, `pick("a, b, c")` | a whole number from 1 to 10; one item at random |
| `item(list, n)`, `count(list)` | the nth item (starting over after the last); how many items |
| `line("C:\names.txt", n)`, `lines(file)` | the nth line of a text file; how many lines |
| `round(x, digits)`, `floor`, `ceil`, `abs`, `min`, `max` | numbers |
| `len`, `upper`, `lower`, `trim`, `left(t, n)`, `right(t, n)`, `mid(t, start, n)` | text |
| `find(t, part)`, `contains(t, part)`, `replace(t, old, new)` | searching and replacing in text |
| `number(t)`, `text(x)`, `if(condition, a, b)` | conversions; a choice |
| `exists(file)`, `now("yyyy-MM-dd HH:mm")`, `clipboard()` | a file check; the date and time; the clipboard's text |

The **Functions…** button in the editors lists them too.

## Ask AI

<img src="../.github/readme/dialog-ask_ai.png" alt="The Ask AI step's editor: a prompt with a variable in it, and the variable that keeps the answer" width="420" align="right">

**Variables and Conditions ▸ Ask AI** sends a prompt to an AI model and keeps the answer in a variable, ready for a Text
step or an If. The prompt can hold variables, for example `Write a short reply to: {=clipboard()}`.

By default it asks [LM Studio](https://lmstudio.ai)'s local server on your own PC: free and private. Load a model in LM
Studio and start its server in its Developer tab.

**File ▸ Settings ▸ AI Server…** can point it at any other server that speaks the OpenAI API (Ollama:
`http://localhost:11434/v1`).

<br clear="right">

**Next:** [Options →](options.md)
