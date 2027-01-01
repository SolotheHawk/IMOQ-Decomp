// mailtbl.cpp -- the desktop mailer's mail table: every mail, and the replies
// the player can send back
//
// ReMail: { mailFlg, title, from, line, sentence }
// MailTbl: { NO, reFlg, mailFlg, title, from, fromNO, line, sentence,
//              oneRes, twoRes }
// Non-ASCII text is Shift-JIS, written as escapes.
// A sentence is `line` strings in one literal, one for each line on the screen.

#include "source/mailtbl.h"

// __sinit_mailtbl.cpp: the static initializer the compiler makes

#if GAME >= 2
ccReMailData ReMail[364] =
#else
ccReMailData ReMail[294] =
#endif
{
    // 0
    {
        0,
        "Thanks",
        "#0",
        2,
        "\0"
        "Thank you. It's good to know.\0"
    },
    // 1
    {
        0,
        "There's no need.",
        "#0",
        3,
        "\0"
        "There's no need for you to risk\0"
        "yourself. I can do it myself.\0"
    },
    // 2
    {
        0,
        "OK",
        "#0",
        2,
        "\0"
        "Let's play again sometime.\0"
    },
    // 3
    {
        0,
        "In \x83\xa6 server",
        "#0",
        3,
        "\0"
        "Lately, I'm in \x83\xa6 server.\0"
        "Let's play again sometime.\0"
    },
    // 4
    {
        0,
        "Got Virus Core",
        "#0",
        4,
        "\0"
        "I got a new Virus Core.\0"
        "We're one step closer!\0"
        "\0"
    },
    // 5
    {
        0,
        "Nothing...",
        "#0",
        2,
        "\0"
        "There's nothing unusual... \0"
    },
    // 6
    {
        0,
        "I hope so",
        "#0",
        4,
        "\0"
        "There's no point being negative\0"
        "about it. Let's just believe\0"
#if GAME >= 2
        "in ourselves.\0"
#else
        "what we've been doin!\0"
#endif
    },
    // 7
    {
        0,
        "I don't know",
        "#0",
        3,
        "\0"
        "I don't know either... \0"
        "I think it's all falling apart...\0"
    },
    // 8
    {
        0,
        "Yeah, later",
        "#0",
        3,
        "\0"
        "I'll e-mail you when I need\0"
        "your help!\0"
    },
    // 9
    {
        0,
        "Not right now...",
        "#0",
        2,
        "\0"
        "I don't have time to play!\0"
    },
    // 10
    {
        0,
        "I'm all right.",
        "#0",
        3,
        "\0"
        "Thanks for the mail.\0"
        "I'm doing all right.\0"
    },
    // 11
    {
        0,
        "I don't know...",
        "#0",
        3,
        "\0"
        "Honestly, I'm getting depressed.\0"
        "What should I do now?\0"
    },
    // 12
    {
        0,
        "Thanks",
        "#0",
        3,
        "\0"
        "Thanks a lot.\0"
        "I feel slightly better.\0"
    },
    // 13
    {
        0,
        "Big Mistake",
        "#0",
        4,
        "\0"
        "I guess it was a big mistake to\0"
        "call Piros... I won't call you\0"
        "again.\0"
    },
    // 14
    {
        0,
        "I'm all right",
        "#0",
        2,
        "\0"
        "Thanks for worrying about me.\0"
    },
    // 15
    {
        0,
        "Not good...",
        "#0",
        3,
        "\0"
        "I don't know what is going on.\0"
        "I'll contact you later.\0"
    },
    // 16
    {
        0,
        "Let's try our best",
        "#0",
        3,
        "\0"
        "I'll work hard as well!\0"
        "\0"
    },
    // 17
    {
        0,
        "I'm beat...",
        "#0",
        3,
        "\0"
        "You're optimistic..\0"
        "I just don't have the energy...\0"
    },
    // 18
    {
        0,
        "Let's obey for now",
        "#0",
        4,
        "\0"
        "That might be true, but since we\0"
        "don't have enough information, \0"
        "let's see what happens...\0"
    },
    // 19
    {
        0,
        "Nothing we can do",
        "#0",
        4,
        "\0"
        "But I don't know what to do so...\0"
        "I guess this is the only option\0"
        "available to us.\0"
    },
    // 20
    {
        0,
        "Roger!",
        "#0",
        2,
        "\0"
        "I'm heading to #Y\x83\xb0 Town#W right now!\0"
    },
    // 21
    {
        0,
        "About time!",
        "#0",
        3,
        "\0"
        "Thanks for the mail!\0"
        "I'm heading straight to #Y\x83\xb0 Town#W.\0"
    },
    // 22
    {
        0,
        "How about you?",
        "#0",
        5,
        "\0"
        "Do you excercise?\0"
        "I bet you're on a team.\0"
        "\0"
        "\0"
    },
    // 23
    {
        0,
        "Well sometimes...",
        "#0",
        5,
        "\0"
        "Aside from PE, I play soccer\0"
        "with my friends...\0"
        "\0"
        "But only once in a while though.\0"
    },
    // 24
    {
        0,
        "Give it a try.",
        "#0",
        2,
        "\0"
        "Soccer is fun.\0"
    },
    // 25
    {
        0,
        "How about you?",
        "#0",
        2,
        "\0"
        "Do you play sports?\0"
    },
    // 26
    {
        0,
        "Sophomore...?!",
        "#0",
        2,
        "\0"
        "A sophomore in high school?\0"
    },
    // 27
    {
        0,
        "Wow!",
        "#0",
        5,
        "\0"
        "You look like you're good at\0"
        "sports...\0"
        "\0"
        "I think...\0"
    },
    // 28
    {
        0,
        "You never told me!",
        "#0",
        3,
        "\0"
#if GAME >= 2
        "I've only seen you online so I've\0"
#else
        "I've only see you online so I\0"
#endif
        "never thought about your age...\0"
    },
    // 29
    {
        0,
        "I'm in 8th grade",
        "#0",
        2,
        "\0"
        "...did you know?\0"
    },
    // 30
    {
        0,
        "Thank you",
        "#0",
        5,
        "\0"
        "Thank you, but it's because\0"
        "you helped me.\0"
        "\0"
        "I couldn't have done it alone.\0"
    },
    // 31
    {
        0,
        "I'll try.",
        "#0",
        3,
        "\0"
        "I'll try hard so I won't let\0"
        "you down! Heh, heh :-).\0"
    },
    // 32
    {
        0,
        "Beef Stew",
        "#0",
        4,
        "\0"
        "I guess beef stew like sukiyaki.\0"
        "I like sukiyaki as well.\0"
        "\0"
    },
    // 33
    {
        0,
        "Apple Pie",
        "#0",
        4,
        "\0"
        "I love apple pie! Vanilla ice\0"
#if GAME >= 2
        "cream on a hot apple pie is the\0"
#else
        "cream on hot apple pie is the\0"
#endif
        "best!\0"
    },
    // 34
    {
        0,
        "Beef Stew",
        "#0",
        2,
        "\0"
        "Beef stew is my favorite!\0"
    },
    // 35
    {
        0,
        "Ginger Pork",
        "#0",
        2,
        "\0"
        "Ginger pork is my favorite!\0"
    },
    // 36
    {
        0,
        "You're a good cook",
        "#0",
        4,
        "\0"
        "Thanks.\0"
        "I'll try it next time.\0"
        "\0"
    },
    // 37
    {
        0,
        "That's disgusting!",
        "#0",
        2,
        "\0"
        "Butter's not any good...\0"
    },
    // 38
    {
        0,
        "Sometimes...",
        "#0",
        5,
        "\0"
        "I get dragged to carry stuff. :-)\0"
        "I was so surprised to find out\0"
        "things I eat are so expensive.\0"
        "\0"
    },
    // 39
    {
        0,
        "When I was little...",
        "#0",
        2,
        "\0"
        "I used to go, but not anymore...\0"
    },
    // 40
    {
        0,
        "Right Now?",
        "#0",
        4,
        "\0"
        "I don't really know...\0"
        "But I guess it's right now.\0"
        "\0"
    },
    // 41
    {
        0,
        "Um...",
        "#0",
        3,
        "\0"
        "You make no sense at all...\0"
        "\0"
    },
    // 42
    {
        0,
        "Good to Have",
        "#0",
        7,
        "\0"
        "I think they're good to have.\0"
        "Don't know about playing them all\0"
        "the time, but it lets you \0"
        "experience things you normally\0"
        "can't.\0"
        "\0"
    },
    // 43
    {
        0,
        "Yeah",
        "#0",
        3,
        "\0"
        "I think if we don't have it\0"
        "we'll just play something else.\0"
    },
    // 44
    {
        0,
        "Are you",
        "#0",
        2,
        "\0"
        "someone that makes games?\0"
    },
    // 45
    {
        0,
        "What?",
        "#0",
        2,
        "\0"
        "I've never heard of it!\0"
    },
    // 46
    {
        0,
        "Really?",
        "#0",
        7,
        "\0"
        "I see.\0"
        "I thought it was an archaic name,\0"
        "but it was from a character in a\0"
        "movie. It's a pretty cool name.\0"
        "\0"
        "\0"
    },
    // 47
    {
        0,
        "Real Name",
        "#0",
        2,
        "\0"
        "I thought it was your real name.\0"
    },
    // 48
    {
        0,
        "Figure",
        "#0",
        4,
        "\0"
        "Action figures?\0"
        "I didn't know that.\0"
        "\0"
    },
    // 49
    {
        0,
        "Wow",
        "#0",
        2,
        "\0"
        "What is it like?\0"
    },
    // 50
    {
        0,
        "That's",
        "#0",
        5,
        "\0"
        "It's not a vase, they call it a\0"
        "\"tokkuri.\"\0"
        "\0"
        "\0"
    },
    // 51
    {
        0,
        "Vase?",
        "#0",
        2,
        "\0"
        "I don't really understand..?\0"
    },
    // 52
    {
        0,
        "Really?",
        "#0",
        2,
        "\0"
        "Like what?\0"
    },
    // 53
    {
        0,
        "Cooked\0",
        "#0",
        2,
        "\0"
        "I like cooked foods.\0"
    },
    // 54
    {
        0,
        "I like them too.",
        "#0",
        4,
        "\0"
        "Octopi are kinda funny, you can't\0"
        "blame them for anything.\0"
        "\0"
    },
    // 55
    {
        0,
        "Octopus?",
        "#0",
        4,
        "\0"
        "A mollusk?\0"
        "As if there's anything else ;-)\0"
        "\0"
    },
    // 56
    {
        0,
        "Huh?",
        "#0",
        2,
        "\0"
        "What do you like about octopi?\0"
    },
    // 57
    {
        0,
        "Um..?",
        "#0",
        2,
        "\0"
        "Um..? Did you mean something else?\0"
    },
    // 58
    {
        0,
        "I'm in 8th grade.",
        "#0",
        6,
        "\0"
        "You're a year older than me.\0"
        "I only started playing this game\0"
        "recently too.\0"
        "\0"
        "It's been fun!\0"
    },
    // 59
    {
        0,
        "Where do you live?",
        "#0",
        3,
        "\0"
        "If it's close, it'd be nice to\0"
        "see each other...\0"
    },
    // 60
    {
        0,
        "I hate all words...",
        "#0",
        2,
        "\0"
        "I keep reading the same lines...\0"
    },
    // 61
    {
        0,
        "I read",
        "#0",
        4,
        "\0"
        "I like science fiction. But\0"
        "books are so expensive... I\0"
        "don't have enough money...\0"
    },
    // 62
    {
        0,
        "After you read it?",
        "#0",
        2,
        "\0"
        "After I read it once, that's it.\0"
    },
    // 63
    {
        0,
        "Favorite books",
        "#0",
        4,
        "\0"
        "Don't you sometimes feel like\0"
        "reading your favorite book again?\0"
        "\0"
    },
#if GAME >= 2
    // 64
    {
        0,
        "Swim?",
        "#0",
        3,
        "\0"
        "Can you swim?\0"
        "\0"
    },
#else
    // 64
    {
        0,
        "I see.",
        "#0",
        3,
        "\0"
        "Can you swim?\0"
        "\0"
    },
#endif
    // 65
    {
        0,
        "I heard",
        "#0",
        3,
        "\0"
        "There are schools without swimming\0"
        "classes.\0"
    },
    // 66
    {
        0,
        "Swim?",
        "#0",
        3,
        "\0"
        "Can you swim?\0"
        "\0"
    },
    // 67
    {
        0,
        "I'm...",
        "#0",
        2,
        "\0"
        "Really not good at swimming.\0"
    },
    // 68
    {
        0,
        "Malibu...",
        "#0",
        4,
        "\0"
        "Oh, I envy you...\0"
        "But doesn't your bike get rusty?\0"
        "\0"
    },
    // 69
    {
        0,
        "Everyday...",
        "#0",
        3,
        "\0"
        "Then you can swim like a dolphin?\0"
        "\0"
    },
    // 70
    {
        0,
        "Mermaid...",
        "#0",
        3,
        "\0"
        "Creature from the Black Lagoon...\0"
        "\0"
    },
    // 71
    {
        0,
        "Resistance",
        "#0",
        2,
        "\0"
        "Since you have no resistance? ;-)\0"
    },
    // 72
    {
        0,
        "I hate it!",
        "#0",
        2,
        "\0"
        "I don't like chocolate!\0"
    },
    // 73
    {
        0,
        "I love it",
        "#0",
        4,
        "\0"
        "I like the crispy chocolates.\0"
        "\0"
        "\0"
    },
    // 74
    {
        0,
        "Sorry",
        "#0",
        3,
        "\0"
        "I don't like jelly beans either.\0"
        "\0"
    },
    // 75
    {
        0,
        "Yeah",
        "#0",
        3,
        "\0"
        "I like jelly beans.\0"
        "\0"
    },
    // 76
    {
        0,
        "Really?",
        "#0",
        3,
        "\0"
        "Can you get that at a convenience\0"
        "store?\0"
    },
    // 77
    {
        0,
        "...",
        "#0",
        5,
        "\0"
        "I don't think that's right...\0"
        "Why don't you just eat\0"
        "chocolate and regular jelly\0"
        "beans...\0"
    },
    // 78
    {
        0,
        "New Flavors",
        "#0",
        2,
        "\0"
        "New flavors come out in the fall?\0"
    },
    // 79
    {
        0,
        "Chocolate Flavored",
        "#0",
        5,
        "\0"
        "Dark chocolate flavored,\0"
        "almond chocolate flavored...\0"
        "Eeeeewwww...\0"
        "\0"
    },
    // 80
    {
        0,
        "I don't know",
        "#0",
        3,
        "\0"
        "Love...\0"
        "\0"
    },
    // 81
    {
        0,
        "No Idea",
        "#0",
        3,
        "\0"
        "I wonder...\0"
        "\0"
    },
    // 82
    {
        0,
        "Hate Yakitori",
        "#0",
        3,
        "\0"
        "Sometimes you get feathers on it,\0"
        "so I don't like it...\0"
    },
    // 83
    {
        0,
        "Don't eat that much",
        "#0",
        4,
        "\0"
        "Yakitori is like an appetizer...\0"
        "I prefer real food.\0"
        "\0"
    },
    // 84
    {
        0,
        "Miso",
        "#0",
        3,
        "\0"
        "I like the BBQ pork miso ramen\0"
        "with scallions.\0"
    },
    // 85
    {
        0,
        "Soy Sauce",
        "#0",
        3,
        "\0"
        "I like the simple flavor of soy\0"
        "sauce.\0"
    },
    // 86
    {
        0,
        "Don't know the movie",
        "#0",
        4,
        "\0"
        "But you must really like Mifune.\0"
        "\0"
        "\0"
    },
    // 87
    {
        0,
        "Might've heard...",
        "#0",
        4,
        "\0"
#if GAME >= 2
        "I may have heard of the title...\0"
#else
        "I may have heard of the tile...\0"
#endif
        "or maybe not... \0"
        "\0"
    },
    // 88
    {
        0,
        "!!",
        "#0",
        4,
        "\0"
        "Wow! \"Hidden Fortress\" is pretty\0"
        "cool!!\0"
        "\0"
    },
    // 89
    {
        0,
        "Really?",
        "#0",
        3,
        "\0"
        "I've never heard of it.\0"
        "\0"
    },
    // 90
    {
        0,
        "I'll watch it!",
        "#0",
        5,
        "\0"
        "After hearing you talk about it,\0"
        "I really want to watch it. I'll\0"
        "watch it soon.\0"
        "\0"
    },
    // 91
    {
        0,
        "Summary",
        "#0",
        4,
        "\0"
        "Can you give me a summary?\0"
        "If it sounds interesting I'll\0"
        "watch it!\0"
    },
    // 92
    {
        0,
        "Really?",
        "#0",
        3,
        "\0"
        "What kind?\0"
        "\0"
    },
    // 93
    {
        0,
        "Okay...",
        "#0",
        2,
        "\0"
#if GAME >= 2
        "...okay ...and?\0"
#else
        "...okay...and?\0"
#endif
    },
    // 94
    {
        0,
        "Recent ones?",
        "#0",
        3,
        "\0"
        "Do you watch recent ones or\0"
        "old ones?"
    },
    // 95
    {
        0,
        "Artsy Films?",
        "#0",
        3,
        "\0"
        "You mean those that no one\0"
        "watches?\0"
    },
    // 96
    {
        0,
        "What is it about?",
        "#0",
        4,
        "\0"
        "Which one was it? If it's good\0"
        "maybe I'll go watch it.\0"
        "\0"
    },
    // 97
    {
        0,
        "Last Weekend",
        "#0",
        3,
        "\0"
        "The one I saw was bad. I need to\0"
        "stop going to cheesy movies...\0"
    },
    // 98
    {
        0,
        "What is it about?",
        "#0",
        3,
        "\0"
        "Is it interesting?\0"
        "\0"
    },
    // 99
    {
        0,
        "Not Interested",
        "#0",
        3,
        "\0"
        "I'm more into comics...\0"
        "\0"
    },
    // 100
    {
        0,
        "Fantasy Novels",
        "#0",
        5,
        "\0"
        "Can you tell me a little more\0"
        "about Lord of the Rings?\0"
        "But no spoilers! :-)\0"
        "\0"
    },
    // 101
    {
        0,
        "Fantasy...",
        "#0",
        3,
        "\0"
        "Sorry, not really interested...\0"
        "\0"
    },
    // 102
    {
        0,
        "Three Books!",
        "#0",
        4,
        "\0"
        "That seems like a pain to read...\0"
        "But I kinda wanna read it now...\0"
        "\0"
    },
    // 103
    {
        0,
        "No Way",
        "#0",
        3,
        "\0"
        "I can't read something that\0"
        "long...\0"
    },
    // 104
    {
        0,
        "?\?\?",
        "#0",
        3,
        "\0"
        "Huh?\0"
        "\0"
    },
    // 105
    {
        0,
        "My hobbies?",
        "#0",
        3,
        "\0"
        "I guess my hobbies are to build\0"
        "models.\0"
    },
    // 106
    {
        0,
        "Jogging",
        "#0",
        2,
        "\0"
        "You like to jog...\0"
    },
    // 107
    {
        0,
        "Um...",
        "#0",
        4,
        "\0"
        "I got a schedule...\0"
        "Did you send it to\0"
        "the wrong address?\0"
    },
    // 108
    {
        0,
        "Oh, I get it",
        "#0",
        3,
        "\0"
        "Training is your hobby, right?\0"
        "\0"
    },
    // 109
    {
        0,
        "Wow",
        "#0",
        3,
        "\0"
        "You train that much every day?\0"
        "\0"
    },
    // 110
    {
        0,
        "Me Too",
        "#0",
        3,
        "\0"
        "Nice to know you!\0"
        "\0"
    },
    // 111
    {
        0,
        "Net...",
        "#0",
        4,
        "\0"
        "Let's introduce ourselves, even\0"
        "if it's only the net. I'm in 8th\0"
        "grade.\0"
    },
    // 112
    {
        0,
        "Marlo's Character",
        "#0",
        4,
        "\0"
        "You're character is so cool.\0"
        "Kinda like a dark, brooding hero.\0"
        "I like it.\0"
    },
    // 113
    {
        0,
        "Yeah",
        "#0",
        3,
        "\0"
        "Let's get to know each other.\0"
        "\0"
    },
    // 114
    {
        0,
        "Actually",
        "#0",
        4,
        "\0"
        "When I first saw you, I thought\0"
        "you were the enemy ;-)\0"
        "\0"
    },
    // 115
    {
        0,
        "Real Marlo",
        "#0",
        4,
        "\0"
#if GAME >= 2
        "Is the real you scary like that\0"
#else
        "is the real you scary like that\0"
#endif
        "as well?\0"
        "\0"
    },
    // 116
    {
        0,
        "Editor of?",
        "#0",
        8,
        "\0"
        "Yeah, nice to know you.\0"
        "So what kind of magazine do\0"
        "you want to be the editor of?\0"
        "Comics? Literary? Fashion?\0"
        "Gossip? Weekly News?\0"
        "\0"
        "\0"
    },
    // 117
    {
        0,
        "Editor in Chief",
        "#0",
        3,
        "\0"
        "How do you become Editor in Chief?\0"
        "\0"
    },
    // 118
    {
        0,
        "Why",
        "#0",
        3,
        "\0"
        "Why do you want to become Editor\0"
        "in Chief?\0"
    },
    // 119
    {
        0,
        "Editor in Chief...",
        "#0",
        4,
        "\0"
        "I don't really get it, but sounds\0"
        "like a demanding job...\0"
        "\0"
    },
    // 120
    {
        0,
        "Too bad",
        "#0",
        5,
        "\0"
        "If you were the President, it\0"
        "would've been fun.\0"
        "\0"
        "\0"
    },
    // 121
    {
        0,
        "Impressions",
        "#0",
        4,
        "\0"
        "If it was an Impression\0"
        "Contest you might've won.\0"
        "So who did you do?\0"
    },
    // 122
    {
        0,
        "Hey",
        "#0",
        3,
        "\0"
        "Yeah right...\0"
        "\0"
    },
    // 123
    {
        0,
        "Really",
        "#0",
        3,
        "\0"
        "Your parents are from Japan?\0"
        "\0"
    },
    // 124
    {
        0,
        "Hey",
        "#0",
        4,
        "\0"
        "That's private property...\0"
        "and it's indoors...\0"
        "\0"
    },
    // 125
    {
        0,
        "I see",
        "#0",
        3,
        "\0"
        "Invite me sometimes.\0"
        "\0"
    },
    // 126
    {
        0,
        "You're good",
        "#0",
        4,
        "\0"
        "Really?\0"
        "Maybe I'll try stand-up as well...\0"
        "\0"
    },
    // 127
    {
        0,
        "Huh?",
        "#0",
        3,
        "\0"
        "That was good?\0"
        "\0"
    },
    // 128
    {
        0,
        "Really?",
        "#0",
        3,
        "\0"
        "Didn't know that.\0"
        "\0"
    },
    // 129
    {
        0,
        "Unusual Weather",
        "#0",
        4,
        "\0"
        "Yeah, I wonder what's happening...\0"
        "\0"
        "\0"
    },
    // 130
    {
        0,
        "Unusual Weather",
        "#0",
        5,
        "\0"
        "Sorry. I don't know either,\0"
        "but it does bother me...\0"
        "\0"
        "\0"
    },
    // 131
    {
        0,
        "Yeah",
        "#0",
        3,
        "\0"
        "Didn't know what to say. :-)\0"
        "\0"
    },
    // 132
    {
        0,
        "Swarms?",
        "#0",
        3,
        "\0"
        "Unusual number of insects...\0"
        "\0"
    },
    // 133
    {
        0,
        "Movie?",
        "#0",
        3,
        "\0"
        "I don't think I've ever seen one.\0"
        "\0"
    },
    // 134
    {
        0,
        "Adventure Flick",
        "#0",
        4,
        "\0"
        "There were all these bugs in\0"
        "the entrance of the room with\0"
        "a treasure box...\0"
    },
    // 135
    {
        0,
        "Sick...",
        "#0",
        3,
        "\0"
        "Let's not talk about bugs...\0"
        "\0"
    },
    // 136
    {
        0,
        "Ah...no",
        "#0",
        3,
        "\0"
        "It's kind of embarrassing if you\0"
        "write it though...\0"
    },
    // 137
    {
        0,
        "No Comment",
        "#0",
        4,
        "\0"
        "That's a secret. ;-)\0"
        "\0"
        "\0"
    },
    // 138
    {
        0,
        "What kind?",
        "#0",
        3,
        "\0"
#if GAME >= 2
        "What kind of card games?\0"
#else
        "What kind of a card game is that?\0"
#endif
        "\0"
    },
    // 139
    {
        0,
        "No",
        "#0",
        3,
        "\0"
        "I hate learning the rules...\0"
        "\0"
    },
    // 140
    {
        0,
        "What is it like?",
        "#0",
        5,
        "\0"
        "What kind of card game? I used\0"
        "to play a lot when I was in grade\0"
        "school so I might get into it.\0"
        ";-)\0"
    },
    // 141
    {
        0,
        "Not interested",
        "#0",
        3,
        "\0"
        "It sounds so nerdy...\0"
        "\0"
    },
    // 142
    {
        0,
        "Sounds interesting",
        "#0",
        3,
        "\0"
        "It sounds interesting...\0"
        "\0"
    },
    // 143
    {
        0,
        "I see",
        "#0",
        3,
        "\0"
        "O-K.\0"
        "\0"
    },
    // 144
    {
        0,
        "Digimon Cards...",
        "#0",
        4,
        "\0"
        "I kinda wanna play it now...\0"
        "\0"
        "\0"
    },
    // 145
    {
        0,
        "Strong Cards",
        "#0",
        5,
        "\0"
        "Basically the guy that has the\0"
        "most strongest cards win...\0"
        "\0"
        "\0"
    },
    // 146
    {
        0,
        "That might be true",
        "#0",
        3,
        "\0"
        "Orca said something like that too.\0"
        "\0"
    },
    // 147
    {
        0,
        "Hmmm",
        "#0",
        3,
        "\0"
        "You think so?\0"
        "\0"
    },
    // 148
    {
        0,
        "Yeah it might be",
        "#0",
        3,
        "\0"
        "Now that I think about it, you\0"
        "might be right.\0"
    },
    // 149
    {
        0,
        "I don't think so",
        "#0",
        3,
        "\0"
        "Don't think too much about it.\0"
        "\0"
    },
    // 150
    {
        0,
        "That's not true",
        "#0",
        7,
        "\0"
        "I don't think it's easy for people\0"
        "to get to know each other. But\0"
        "now, we're aiming for the same\0"
        "goal. I think that's good enough.\0"
        "\0"
        "\0"
    },
    // 151
    {
        0,
        "Really?",
        "#0",
        4,
        "\0"
        "But doesn't everyone hide their\0"
        "true selves?\0"
        "\0"
    },
    // 152
    {
        0,
        "I don't know",
        "#0",
        4,
        "\0"
        "I don't really  know. But I think\0"
        "it's possible to think of each\0"
        "other.\0"
    },
    // 153
    {
        0,
        "Yeah",
        "#0",
        3,
        "\0"
        "I'm sure.\0"
        "\0"
    },
    // 154
    {
        0,
        "Friendship",
        "#0",
        3,
        "\0"
        "I'll have to think about that\0"
        "one...\0"
    },
    // 155
    {
        0,
        "Tea...",
        "#0",
        3,
        "\0"
        "is different from friendship...\0"
        "\0"
    },
    // 156
    {
        0,
        "No...",
        "#0",
        4,
        "\0"
        "I didn't mean to think about it in\0"
#if GAME >= 2
        "that way... oh well. :-)\0"
#else
        "that way...oh well. :-)\0"
#endif
        "\0"
    },
    // 157
    {
        0,
        "Surprising",
        "#0",
        4,
        "\0"
        "You actually think about different\0"
        "things. I'll have to change my\0"
        "opinion about you.\0"
    },
    // 158
    {
        0,
        "Friends?",
        "#0",
        4,
        "\0"
        "This just crossed my mind, but\0"
        "are friends people you can just\0"
        "say anything to?\0"
    },
    // 159
    {
        0,
        "Piros",
        "#0",
        3,
        "\0"
        "You are a very interesting man.\0"
        "\0"
    },
    // 160
    {
        0,
        "Yeah",
        "#0",
        5,
        "\0"
        "I know him. He's the one\0"
        "that dueled with Kojiro\0"
        "and won... right?\0"
        "\0"
    },
    // 161
    {
        0,
        "Not Really",
        "#0",
        4,
        "\0"
        "I don't know much, but I've heard\0"
        "of the name.\0"
        "\0"
    },
    // 162
    {
        0,
        "Really?",
        "#0",
        3,
        "\0"
        "I thought it was fiction.\0"
        "\0"
    },
    // 163
    {
        0,
        "Yeah",
        "#0",
        5,
        "\0"
        "He's ambidextrous like me.\0"
        "Of course, a little different from\0"
        "me. :-)\0"
        "\0"
    },
    // 164
    {
        0,
        "Ambidextrous",
        "#0",
        5,
        "\0"
        "Samurai fits you best. I hope you\0"
        "can be an ambidextrous samurai.\0"
        "\0"
        "\0"
    },
    // 165
    {
        0,
        "Then",
        "#0",
        4,
        "\0"
        "When you create a new character,\0"
        "that one will be a Twin Blade.\0"
        "\0"
    },
    // 166
    {
        0,
        "Cute",
        "#0",
        3,
        "\0"
        "Cats are so cute.\0"
        "\0"
    },
    // 167
    {
        0,
        "You don't mean...",
        "#0",
        3,
        "\0"
        "...to eat them, right?\0"
        "\0"
    },
    // 168
    {
        0,
        "Huh?",
        "#0",
        4,
        "\0"
        "Not as food, right?\0"
        "Right?\0"
        "\0"
    },
    // 169
    {
        0,
        "What about them?",
        "#0",
        3,
        "\0"
        "Do you like their meowing?\0"
        "\0"
    },
    // 170
    {
        0,
        "Way of life?",
        "#0",
        3,
        "\0"
        "What do you mean by that?\0"
        "\0"
    },
    // 171
    {
        0,
        "Don't kiss up?",
        "#0",
        3,
        "\0"
        "Like they're whimsical and they \0"
        "don't listen to you?\0"
    },
    // 172
    {
        0,
        "Food",
        "#0",
        3,
        "\0"
        "I wanna try sometime...\0"
        "\0"
    },
    // 173
    {
        0,
        "Hamburger",
        "#0",
        3,
        "\0"
        "I don't like hamburgers that much.\0"
        "\0"
    },
    // 174
    {
        0,
        "Good enough!",
        "#0",
        3,
        "\0"
        "I love all three.\0"
        "\0"
    },
    // 175
    {
        0,
        "Only three?",
        "#0",
        3,
        "\0"
        "That'll get boring fast...\0"
        "\0"
    },
    // 176
    {
        0,
        "Beef Stew",
        "#0",
        3,
        "\0"
        "I like one with bunch of flavors.\0"
        "\0"
    },
    // 177
    {
        0,
        "Steak",
        "#0",
        4,
        "\0"
        "There's foie gras and truffles\0"
        "on top of a filet steak...\0"
        "\0"
    },
    // 178
    {
        0,
        "Dog?",
        "#0",
        3,
        "\0"
        "What about it?\0"
        "\0"
    },
    // 179
    {
        0,
        "Please",
        "#0",
        5,
        "\0"
        "I have no idea what you're trying\0"
        "to say, so please write the body\0"
        "of the e-mail.\0"
        "\0"
    },
    // 180
    {
        0,
        "Puppies",
        "#0",
        4,
        "\0"
        "Puppies are so cute. I always\0"
        "smile when I feel how cuddly they\0"
        "are.\0"
    },
    // 181
    {
        0,
        "It follows you",
        "#0",
        5,
        "\0"
        "I was playing with a puppy on the\0"
        "way to school and it followed me.\0"
        "I got scolded by my teacher...\0"
        "\0"
    },
    // 182
    {
        0,
        "You like dogs?",
        "#0",
        4,
        "\0"
        "You say they're a bother, but you\0"
        "like dogs.\0"
        "\0"
    },
    // 183
    {
        0,
        "30 minutes!!",
        "#0",
        3,
        "\0"
        "Dogs have stamina.\0"
        "\0"
    },
    // 184
    {
        0,
        "Uh-huh",
        "#0",
        4,
        "\0"
        "...and you are...?\0"
        "\0"
        "\0"
    },
    // 185
    {
        0,
        "Coolness",
        "#0",
        5,
        "\0"
        ">This is the only moment I feel\0"
        ">in touch with myself.\0"
        "\0"
        "That just sounds totally cool!\0"
    },
    // 186
    {
        0,
        "Sounds Like",
        "#0",
        3,
        "\0"
        "You sound like a guy from one of\0"
        "those hard core cop shows.\0"
    },
    // 187
    {
        0,
        "Drunk",
        "#0",
        3,
        "\0"
        "Are you drunk?\0"
        "\0"
    },
    // 188
    {
        0,
        "Wannabe",
        "#0",
        10,
        "\0"
        "Yeah, those guys are really\0"
        "cool, but it's hard to get to\0"
        "know them and stuff, you know?\0"
        "Wannabe's on the other hand, I\0"
        "think I can be friends with,\0"
        "because you're not lying to \0"
        "yourself.\0"
        "\0"
        "\0"
    },
    // 189
    {
        0,
        "Fake",
        "#0",
        4,
        "\0"
        "I don't know, it sounds all fake\0"
        "to me.\0"
        "\0"
    },
    // 190
    {
        0,
        "Badminton?",
        "#0",
        3,
        "\0"
        "Isn't it pretty brutal?\0"
        "\0"
    },
    // 191
    {
        0,
        "Thanks",
        "#0",
        3,
        "\0"
        "I'll do that.\0"
        "\0"
    },
    // 192
    {
        0,
        "Oh?",
        "#0",
        3,
        "\0"
        "You can cook?\0"
        "\0"
    },
    // 193
    {
        0,
        "Too dry",
        "#0",
        5,
        "\0"
        "How can you go to a class\0"
        "like that? It's so dry and\0"
        "hot... how can you\0"
        "concentrate?\0"
    },
    // 194
    {
        0,
        "Art",
        "#0",
        3,
        "\0"
        "I admire people who can draw.\0"
        "\0"
    },
    // 195
    {
        0,
        "Art class",
        "#0",
        5,
        "\0"
        "Say, that's the class where they\0"
        "teach you how to pull out doves\0"
        "and bunnies from hats, right?\0"
        "\0"
    },
    // 196
    {
        0,
        "I see",
        "#0",
        4,
        "\0"
        "That's gonna be a long series.\0"
        "Who's the author?\0"
        "\0"
    },
    // 197
    {
        0,
        "...",
        "#0",
        3,
        "\0"
        "I don't even want to know...\0"
        "\0"
    },
    // 198
    {
        0,
        "I see",
        "#0",
        3,
        "\0"
        "A language book, eh?\0"
        "\0"
    },
    // 199
    {
        0,
        "OK",
        "#0",
        3,
        "\0"
        "Is this going anywhere?\0"
        "\0"
    },
    // 200
    {
        0,
        "Is that...",
        "#0",
        3,
        "\0"
        "What I think it is?\0"
        "\0"
    },
    // 201
    {
        0,
        "Man!",
        "#0",
        3,
        "\0"
        "You've still got so much to go!\0"
        "\0"
    },
    // 202
    {
        0,
        "Thank you",
        "#0",
        4,
        "\0"
        "Saiba All-Female College High\0"
        "School... sounds impressive.\0"
        "\0"
    },
    // 203
    {
        0,
        "Me as well",
        "#0",
        3,
        "\0"
        "I'm in 8th grade.\0"
        "\0"
    },
    // 204
    {
        0,
        "I see",
        "#0",
        3,
        "\0"
        "It's a stereotype.\0"
        "\0"
    },
    // 205
    {
        0,
        "School buses",
        "#0",
        3,
        "\0"
        "You don't have them?\0"
        "\0"
    },
    // 206
    {
        0,
        "Field Trip",
        "#0",
        5,
        "\0"
        "I heard that you guys go to\0"
        "really great places on your\0"
        "field trip. So where do you\0"
        "guys go?\0"
    },
    // 207
    {
        0,
        "...",
        "#0",
        3,
        "\0"
        "I think he's over protective...\0"
        "\0"
    },
    // 208
    {
        0,
        "You suck!",
        "#0",
        3,
        "\0"
        "Of course I wasn't that different.\0"
        "But yeah, it was kinda lonely.\0"
    },
    // 209
    {
        0,
        "Me Too",
        "#0",
        5,
        "\0"
        "When I first met you, I only\0"
        "started the game, and I felt\0"
        "lonely too.\0"
        "\0"
    },
    // 210
    {
        0,
        "Yeah...",
        "#0",
        5,
        "\0"
        "I didn't know what to do, so I was\0"
        "all flustered...\0"
        "\0"
        "\0"
    },
    // 211
    {
        0,
        "But",
        "#0",
        3,
        "\0"
        "Why did you ask me to come along?\0"
        "\0"
    },
    // 212
    {
        0,
        "Yeah really",
        "#0",
        2,
        "\0"
        "You never know...\0"
    },
    // 213
    {
        0,
        "The Incident",
        "#0",
        5,
        "\0"
        "This is only if you feel like it,\0"
        "but were you watching when your\0"
        "brother was in a coma?\0"
        "\0"
    },
    // 214
    {
        0,
        "Yeah",
        "#0",
        5,
        "\0"
        "We only met each other just\0"
        "recently, but it feels like we've\0"
        "been friends for a long time...\0"
        "Kinda weird. :-)\0"
    },
    // 215
    {
        0,
        "Me too",
        "#0",
        5,
        "\0"
        "I feel that way sometimes too.\0"
        "Like, I wonder what would\0"
        "BlackRose say, and stuff. :-)\0"
        "\0"
    },
    // 216
    {
        0,
        "Pretend",
        "#0",
        3,
        "\0"
        "you're not home or something.\0"
        "\0"
    },
    // 217
    {
        0,
        "Well",
        "#0",
        3,
        "\0"
        "it's their job... :-)\0"
        "\0"
    },
    // 218
    {
        0,
        "Pretend",
        "#0",
        3,
        "\0"
        "that you're not home and just\0"
        "don't answer the phone.\0"
    },
    // 219
    {
        0,
        "Yeah",
        "#0",
        3,
        "\0"
        "There's nothing you can do about\0"
        "it.\0"
    },
    // 220
    {
        0,
        "Hair",
        "#0",
        4,
        "\0"
        "Mistral with messed up hair...\0"
        "that's kinda cute. ;-)\0"
        "\0"
    },
    // 221
    {
        0,
        "Subway",
        "#0",
        4,
        "\0"
        "I've never been on the subway\0"
        "during rush hour...sounds awful.\0"
        "\0"
    },
    // 222
    {
        0,
        "Age",
        "#0",
        6,
        "\0"
        "How old are you? I'm in 8th grade.\0"
        "\0"
        "Oh, wait. I'm not supposed to ask\0"
        "a woman about her age right? :-)\0"
        "\0"
    },
    // 223
    {
        0,
        "...",
        "#0",
        3,
        "\0"
        "Uh-huh.\0"
        "\0"
    },
    // 224
    {
        0,
        "My friend",
        "#0",
        6,
        "\0"
        "I have a friend that doesn't eat\0"
        "any vegetables, but he'll eat\0"
        "potatoes and corn.\0"
        "\0"
        "He just doesn't like green stuff.\0"
    },
    // 225
    {
        0,
        "That's not good",
        "#0",
        4,
        "\0"
        "If you don't eat right, you'll get\0"
        "sick later on in life ;-)\0"
        "\0"
    },
    // 226
    {
        0,
        "Friend",
        "#0",
        4,
        "\0"
        "I have a friend who doesn't like\0"
        "lima beans as well.\0"
        "\0"
    },
    // 227
    {
        0,
        "Well",
        "#0",
        3,
        "\0"
        "If you understand it, then you\0"
        "should just try and eat it.\0"
    },
    // 228
    {
        0,
        "Food",
        "#0",
        5,
        "\0"
        "I couldn't eat mushrooms before,\0"
        "but when I actually tried, it was\0"
        "pretty good.\0"
        "\0"
    },
    // 229
    {
        0,
        "Carrots",
        "#0",
        3,
        "\0"
#if GAME >= 2
        "I don't like them... especially\0"
        "half-boiled... eeeh\0"
#else
        "I don't like them...especially\0"
        "half-boiled...eeeh\0"
#endif
    },
    // 230
    {
        0,
        "School Lunch",
        "#0",
        4,
        "\0"
#if GAME >= 2
        "School lunches... we have to bring\0"
#else
        "School lunches...we have to bring\0"
#endif
        "our own lunch.\0"
        "\0"
    },
    // 231
    {
        0,
        "Corn",
        "#0",
        4,
        "\0"
        "Why don't you eat it with corn\0"
        "or apple sauce?\0"
        "\0"
    },
    // 232
    {
        0,
        "Honestly",
        "#0",
        4,
        "\0"
        "I think I'll say no. I don't\0"
        "think I can go out with\0"
        "someone I don't really know...\0"
    },
    // 233
    {
        0,
        "As a Friend",
        "#0",
        2,
        "\0"
        "Isn't that a good answer?\0"
    },
    // 234
    {
        0,
        "Honestly",
        "#0",
        4,
        "\0"
        "that might be true. Especially if\0"
        "you don't feel like it, then you\0"
        "should just say so.\0"
    },
    // 235
    {
        0,
        "Sorry",
        "#0",
        4,
        "\0"
        "I've never been in that kind of\0"
        "situation, so I don't know.\0"
        "\0"
    },
    // 236
    {
        0,
        "It's hard",
        "#0",
        4,
        "\0"
        "Even if you honestly say it, it\0"
        "doesn't change the fact that\0"
        "she's going to be sad...\0"
    },
    // 237
    {
        0,
        "I'm not good",
        "#0",
        3,
        "\0"
        "with those types of things. Why\0"
        "don't you ask BlackRose?\0"
    },
    // 238
    {
        0,
        "Understand",
        "#0",
        6,
        "\0"
        "I think lying for now, isn't good.\0"
        "I'm sure she'll understand if you\0"
        "honestly tell her your feelings.\0"
        "\0"
        "\0"
    },
    // 239
    {
        0,
        "But",
        "#0",
        3,
        "\0"
        "she'll probably say that you're\0"
        "just trying to please everyone.\0"
    },
    // 240
    {
        0,
        "Time Machine",
        "#0",
        6,
        "\0"
        "I don't know about the meaning of\0"
        "life, but I've thought about a\0"
        "time machine.\0"
        "\0"
        "\0"
    },
    // 241
    {
        0,
        "Life...",
        "#0",
        3,
        "\0"
        "I'll think about it.\0"
        "\0"
    },
    // 242
    {
        0,
        "Maybe",
        "#0",
        3,
        "\0"
#if GAME >= 2
        "It already exists.\0"
#else
        "It already exsists.\0"
#endif
        "\0"
    },
    // 243
    {
        0,
        "Impossible",
        "#0",
        4,
        "\0"
        "I don't know the details, but\0"
        "I've read that it's physically\0"
        "impossible to build one.\0"
    },
    // 244
    {
        0,
        "Time Machine",
        "#0",
        7,
        "\0"
        "I've thought about it a bit. These\0"
        "days we can go to places that used\0"
        "to take months on a ship in just a\0"
        "few hours. I think that's a type\0"
        "of a time machine.\0"
        "\0"
    },
    // 245
    {
        0,
        "If it exists",
        "#0",
        3,
        "\0"
        "I wanna see a real dinosaur.\0"
        "\0"
    },
    // 246
    {
        0,
        "Yeah",
        "#0",
        3,
        "\0"
        "Let me hear about it!\0"
        "\0"
    },
    // 247
    {
        0,
        "No",
        "#0",
        3,
        "\0"
        "Not really interested...\0"
        "\0"
    },
    // 248
    {
        0,
        "What kind?",
        "#0",
        4,
        "\0"
        "It's not a samurai period piece,\0"
        "right? What kind of a story is it?\0"
        "\0"
    },
    // 249
    {
        0,
        "Beard is Red?",
        "#0",
        3,
        "\0"
        "Red Beard's beard is red?\0"
        "\0"
    },
    // 250
    {
        0,
        "Maybe I'll watch",
        "#0",
        6,
        "\0"
        "After talking to you, I kinda want\0"
        "to watch a Mifune movie.\0"
        "\0"
        "\0"
        "\0"
    },
    // 251
    {
        0,
        "Tell me little more",
        "#0",
        4,
        "\0"
        "I'm getting interested so tell me\0"
        "a little more.\0"
        "\0"
    },
    // 252
    {
        0,
        "Yeah",
        "#0",
        3,
        "\0"
        "I like them.\0"
        "\0"
    },
    // 253
    {
        0,
        "No",
        "#0",
        4,
        "\0"
        "I don't really like them.\0"
        "There's some that are\0"
        "venomous.\0"
    },
    // 254
    {
        0,
        "I see",
        "#0",
        3,
        "\0"
        "That's kind of sad.\0"
        "\0"
    },
    // 255
    {
        0,
        "Imagination",
        "#0",
        3,
        "\0"
        "That's just your imagination.\0"
        "\0"
    },
    // 256
    {
        0,
        "I get it",
        "#0",
        4,
        "\0"
        "Do the names of the areas you take\0"
        "me to have flower names because you\0"
        "like flowers?\0"
    },
    // 257
    {
        0,
        "I heard",
        "#0",
        4,
        "\0"
        "There are flowers you can eat. I\0"
        "wonder what they taste like...\0"
        "\0"
    },
    // 258
    {
        0,
        "Beforehand",
        "#0",
        4,
        "\0"
        "You're pretty clumsy. :-) Just\0"
        "take a deep breath before you\0"
        "hold the bar.\0"
    },
    // 259
    {
        0,
        ":-)",
        "#0",
        3,
        "\0"
        "I would've paid to see that one.\0"
        "\0"
    },
    // 260
    {
        0,
        "Good",
        "#0",
        4,
        "\0"
        "Everyone's good at different\0"
        "things so you shouldn't worry\0"
        "too much.\0"
    },
    // 261
    {
        0,
        "Do you train?",
        "#0",
        4,
        "\0"
        "If you don't have the basic\0"
        "physical strength, you can't\0"
        "do much.\0"
    },
    // 262
    {
        0,
        "Flexed Arm Hang",
        "#0",
        5,
        "\0"
        "Grip the bar tight and take a\0"
        "deep breath. I'm sure you can\0"
        "do it. Just don't give up.\0"
        "\0"
    },
    // 263
    {
        0,
        "Yeah right",
        "#0",
        4,
        "\0"
        "You actually believed that?\0"
        "\0"
        "\0"
    },
    // 264
    {
        0,
        "What is it?",
        "#0",
        3,
        "\0"
        "Did something happen to the puppy?\0"
        "\0"
    },
    // 265
    {
        0,
        "?",
        "#0",
        6,
        "\0"
        "I don't know what you're trying\0"
        "to say! Please write the body of\0"
        "the e-mail. I beg of you!!!\0"
        "\0"
        "\0"
    },
    // 266
    {
        0,
        "Raining",
        "#0",
        4,
        "\0"
        "It's raining so it must be taking\0"
        "shelter somewhere, but yeah, I'm\0"
        "worried too.\0"
    },
    // 267
    {
        0,
        "Slept In",
        "#0",
        3,
        "\0"
        "It's a puppy. I'm sure it just\0"
        "slept in late.\0"
    },
    // 268
    {
        0,
        "Don't worry",
        "#0",
        4,
        "\0"
        "Tomorrow, I'm sure it'll come out\0"
        "to see you.\0"
        "\0"
    },
    // 269
    {
        0,
        "You ate it?",
        "#0",
        3,
        "\0"
        "What did it taste like?\0"
        "\0"
    },
    // 270
    {
        0,
        "That's true",
        "#0",
        4,
        "\0"
        "But I'm just trying to do the\0"
        "best I can from the options\0"
        "that I have.\0"
    },
    // 271
    {
        0,
        "You're right",
        "#0",
        3,
        "\0"
        "It is weird...\0"
        "\0"
    },
    // 272
    {
        0,
        "Jaded",
        "#0",
        3,
        "\0"
        "You're really jaded, you know\0"
        "that? ;-)\0"
    },
    // 273
    {
        0,
        "I know.",
        "#0",
        4,
        "\0"
        "I can tell by looking at you.\0"
        "Or else, I wouldn't ask you to\0"
        "come along.\0"
    },
    // 274
    {
        0,
        "Sorry",
        "#0",
        3,
        "\0"
        "I didn't mean it like that.\0"
        "\0"
    },
    // 275
    {
        0,
        "You!!!",
        "#0",
        3,
        "\0"
        "You're just impossible! You know\0"
        "that?\0"
    },
    // 276
    {
        0,
        "B-day Money",
        "#0",
        4,
        "\0"
        "I save up the money I get from my\0"
        "grandparents for birthday. I\0"
        "wonder how much I have now?\0"
    },
    // 277
    {
        0,
        "Save Money",
        "#0",
        4,
        "\0"
        "I've never saved money before. I\0"
        "just use up whatever I have.\0"
        "\0"
    },
    // 278
    {
        0,
        "No Problem",
        "#0",
        4,
        "\0"
        "I bought a bike the other day with\0"
        "the money I saved.\0"
        "\0"
    },
    // 279
    {
        0,
        "Really?",
        "#0",
        3,
        "\0"
        "I'm getting worried now...\0"
        "\0"
    },
    // 280
    {
        0,
        "Heh heh",
        "#0",
        3,
        "\0"
#if GAME >= 2
        "That's pretty funny.\0"
#else
        "That's pretty funny\0"
#endif
        "\0"
    },
    // 281
    {
        0,
        "Uh-huh",
        "#0",
        3,
        "\0"
        "That's a joke, right?\0"
        "\0"
    },
    // 282
    {
        0,
        "Yeah",
        "#0",
        3,
        "\0"
        "It's hard to pick the one you\0"
        "want.\0"
    },
    // 283
    {
        0,
        "That's true.",
        "#0",
        5,
        "\0"
        "I mean, technically, canned juices\0"
        "are canned items too, right? I\0"
        "wonder how many different types\0"
        "there are.\0"
    },
    // 284
    {
        0,
        "You're right",
        "#0",
        3,
        "\0"
        "Canned peaches, canned oranges...\0"
        "\0"
    },
    // 285
    {
        0,
        "Yeah",
        "#0",
        4,
        "\0"
        "But I don't know about canned air,\0"
        "though...\0"
        "\0"
    },
    // 286
    {
        0,
        "Uh...",
        "#0",
        3,
        "\0"
        "...that's cat food...\0"
        "\0"
    },
    // 287
    {
        0,
        "Sounds tasty",
        "#0",
        3,
        "\0"
        "...\0"
        "\0"
    },
    // 288
    {
        0,
        "Picky about Rice",
        "#0",
        4,
        "\0"
        "You're father's picky about rice?\0"
        "He's interesting.\0"
        "\0"
    },
    // 289
    {
        0,
        "Not bit",
        "#0",
        4,
        "\0"
        "I think he is pretty neurotic...\0"
        "Feelings of rice...\0"
        "\0"
    },
    // 290
    {
        0,
        "Not Right",
        "#0",
        3,
        "\0"
        "I think the smiley is at a wrong\0"
        "point.\0"
    },
    // 291
    {
        0,
        "Is he?",
        "#0",
        3,
        "\0"
        "I wonder what happened to that\0"
        "poor guy...\0"
    },
    // 292
    {
        0,
        "Don't worry",
        "#0",
        5,
        "\0"
        "You're little off, but it's very\0"
        "Ryoko-ish, so just stay the way\0"
        "you are.\0"
        "\0"
    },
    // 293
    {
        0,
        "...",
        "#0",
        3,
        "\0"
#if GAME >= 2
        "I don't think it's a \"bit.\" :-)\0"
#else
        "I don't think it's a \"bit\". :-)\0"
#endif
        "\0"
    },
#if GAME >= 2
    // 294
    {
        0,
        "I want to know",
        "#0",
        4,
        "\0"
        "Please tell me.\0"
        "\0"
        "#R\0"
    },
    // 295
    {
        0,
        "Not really interested",
        "#0",
        5,
        "\0"
        "It doesn't matter any more, so\0"
        "it's fine.\0"
        "\0"
        "#R\0"
    },
    // 296
    {
        0,
        "Why?",
        "#0",
        5,
        "\0"
        "Why did Morganna do that to\0"
        "Tsukasa?\0"
        "\0"
        "#R\0"
    },
    // 297
    {
        0,
        "Unbelievable!",
        "#0",
        5,
        "\0"
        "Morganna was doing that from that\0"
        "long ago?! That's unbelievable!\0"
        "\0"
        "#R\0"
    },
    // 298
    {
        0,
        "Umm...",
        "#0",
        5,
        "\0"
        "It's getting difficult... It takes\0"
        "too much time, so it's fine.\0"
        "\0"
        "#R\0"
    },
    // 299
    {
        0,
        "So?",
        "#0",
        4,
        "\0"
        "So what happened to Tsukasa? Was\0"
        "he able to log out?\0"
        "#R\0"
    },
    // 300
    {
        0,
        "That's great!",
        "#0",
        4,
        "\0"
        "I'm glad.\0"
        "\0"
        "#R\0"
    },
    // 301
    {
        0,
        "May be...",
        "#0",
        6,
        "\0"
        "The Tsukasa in \"The World\" right\0"
        "now isn't the Tsukasa that logged\0"
        "out...? Is he even a player?\0"
        "\0"
        "#R\0"
    },
    // 302
    {
        0,
        "The World",
        "#0",
        5,
        "\0"
        "What's going to happen to it now?\0"
        "\0"
        "\0"
        "#R\0"
    },
    // 303
    {
        0,
        "Sorry",
        "#0",
        5,
        "\0"
        "Oh, I can't handle those! Ask Wiseman\0"
        "or something.\0"
        "\0"
        "#R\0"
    },
    // 304
    {
        0,
        "Because...",
        "#0",
        5,
        "\0"
        "I want to know more about you... and\0"
        "because I want to.\0"
        "\0"
        "\0"
    },
    // 305
    {
        0,
        "Whatever",
        "#0",
        4,
        "\0"
        "Sorry to bother you.\0"
        "\0"
        "\0"
    },
    // 306
    {
        0,
        "Actually",
        "#0",
        4,
        "\0"
        "My memories are jumbled up too. I'm\0"
        "really forgetful these days.\0"
        "\0"
    },
    // 307
    {
        0,
        "Um...",
        "#0",
        4,
        "\0"
        "Can't you remember anything? Like\0"
        "about people you know and stuff...?\0"
        "\0"
    },
    // 308
    {
        0,
        "Girl",
        "#0",
        3,
        "\0"
        "You mean Aura?\0"
        "\0"
    },
    // 309
    {
        0,
        "Umm...",
        "#0",
        4,
        "\0"
        "I really don't understand what you\0"
        "are talking about... are you awake?\0"
        "\0"
    },
    // 310
    {
        0,
        "I give up!",
        "#0",
        5,
        "\0"
        "You're not really making much sense.\0"
        "Are you all right?\0"
        "\0"
        "\0"
    },
    // 311
    {
        0,
        "She awakened!",
        "#0",
        3,
        "\0"
        "Aura awakened!\0"
        "\0"
    },
    // 312
    {
        0,
        "Thanks",
        "#0",
        6,
        "\0"
        "Then I better thank you!\0"
        "\0"
        "This world was saved because you\0"
        "awakened Aura!\0"
        "\0"
    },
    // 313
    {
        0,
        "How?!",
        "#0",
        5,
        "\0"
        "How did you awake her? Did you do\0"
        "something? Can you tell me in more\0"
        "details?!\0"
        "\0"
    },
    // 314
    {
        0,
        "Don't worry",
        "#0",
        4,
        "\0"
        "Just take it slowly. There's no rush\0"
        "to remember things.\0"
        "\0"
    },
    // 315
    {
        0,
        "Sorry",
        "#0",
        3,
        "\0"
        "I don't understand.\0"
        "\0"
    },
    // 316
    {
        0,
        "Crimson Knights",
        "#0",
        3,
        "\0"
        "Is it the name of the team that you\0"
        "were a part of?\0"
    },
    // 317
    {
        0,
        "OK",
        "#0",
        5,
        "\0"
        "Then you want to make the White\0"
        "Knights? Hey, red and white goes\0"
        "well together. :-)\0"
        "\0"
    },
    // 318
    {
        0,
        "Pain",
        "#0",
        3,
        "\0"
        "I like pain.\0"
        "\0"
    },
    // 319
    {
        0,
        "For you",
        "#0",
        4,
        "\0"
        "Was the Crimson Knights a burden?\0"
        "\0"
        "\0"
    },
    // 320
    {
        0,
        "You shouldn't",
        "#0",
        8,
        "\0"
        "Don't think that everything is\0"
        "because of you. I was scolded for\0"
        "that too, like \"What the hell am I\0"
        "supposed to do, if you're like that?!\"\0"
        ":-)\0"
        "\0"
        "\0"
    },
    // 321
    {
        0,
        "If you think so",
        "#0",
        4,
        "\0"
        "May be it is, if you think so. I\0"
        "really can't say much about it.\0"
        "\0"
    },
    // 322
    {
        0,
        "Important Thing",
        "#0",
        6,
        "\0"
        "What is it that you want to do the\0"
        "most now? If you know what that is,\0"
        "then you don't need to be worried.\0"
        "\0"
        "\0"
    },
    // 323
    {
        0,
        "And then...",
        "#0",
        5,
        "\0"
        "...I met you. Hey, do you want to\0"
        "meet up in the real world?\0"
        "\0"
        "\0"
    },
    // 324
    {
        0,
        "No",
        "#0",
        4,
        "\0"
        "I have a feeling that I'm not going\0"
        "to like you.\0"
        "\0"
    },
    // 325
    {
        0,
        "Huh?",
        "#0",
        3,
        "\0"
        "What do you like about me?\0"
        "\0"
    },
    // 326
    {
        0,
        "Why?",
        "#0",
        4,
        "\0"
        "Why do you know about the bracelet?!\0"
        "You're really freaky.\0"
        "\0"
    },
    // 327
    {
        0,
        "You knew?",
        "#0",
        3,
        "\0"
        "I forgot to explain it...\0"
        "\0"
    },
    // 328
    {
        0,
        "Aura",
        "#0",
        3,
        "\0"
        "I got it from a girl name Aura.\0"
        "\0"
    },
    // 329
    {
        0,
        "Not",
        "#0",
        3,
        "\0"
        "Not the Avery sisters.\0"
        "\0"
    },
    // 330
    {
        0,
        "What?",
        "#0",
        4,
        "\0"
        "The person who says \"idiot,\" is\0"
        "the idiot! :-(\0"
        "\0"
    },
    // 331
    {
        0,
        "Idiot",
        "#0",
        3,
        "\0"
        "Yeah, I might be. People say that I\0"
        "miss the point a lot. :-)\0"
    },
    // 332
    {
        0,
        "Sorry...",
        "#0",
        4,
        "\0"
        "I can't give this to someone else.\0"
        "\0"
        "\0"
    },
    // 333
    {
        0,
        "Sure",
        "#0",
        4,
        "\0"
        "AS IF!\0"
        "\0"
        "\0"
    },
    // 334
    {
        0,
        "So",
        "#0",
        3,
        "\0"
        "Did you remember something?\0"
        "\0"
    },
    // 335
    {
        0,
        "Don't worry about it.",
        "#0",
        3,
        "\0"
        "There's a lot of junk mails like that\0"
        "these days.\0"
    },
    // 336
    {
        0,
        "Is that...",
        "#0",
        4,
        "\0"
        "...love? <JK>\0"
        "\0"
        "\0"
    },
    // 337
    {
        0,
        "Fate",
        "#0",
        3,
        "\0"
        "Was I able to change your fate in a\0"
        "good direction?\0"
    },
    // 338
    {
        0,
        "Then...",
        "#0",
        3,
        "\0"
        "Are you enjoying your current life?\0"
        "\0"
    },
    // 339
    {
        0,
        "Hey!",
        "#0",
        2,
        "\0"
        "Don't criticize!\0"
    },
    // 340
    {
        0,
        "You two",
        "#0",
        3,
        "\0"
        "You guys really like each other, don't\0"
        "you?\0"
    },
    // 341
    {
        0,
        "Me",
        "#0",
        4,
        "\0"
        "I'm bored of your mails.\0"
        "\0"
        "\0"
    },
    // 342
    {
        0,
        "You",
        "#0",
        6,
        "\0"
        "I think you have changed.\0"
        "\0"
        "Before, you never talked about other\0"
        "people.\0"
        "\0"
    },
    // 343
    {
        0,
        "Past Life",
        "#0",
        6,
        "\0"
        "May be we knew each other in our past\0"
        "life. :-)\0"
        "\0"
        "I was a Lepidosiren paradoxa in my\0"
        "past life.\0"
    },
    // 344
    {
        0,
        "Don't Apologize",
        "#0",
        5,
        "\0"
        "We're friends, so it's fine. Don't\0"
        "be sorry. :-)\0"
        "\0"
        "\0"
    },
    // 345
    {
        0,
        "Umm...",
        "#0",
        4,
        "\0"
        "I don't like people that keep\0"
        "apologizing.\0"
        "\0"
    },
    // 346
    {
        0,
        "Mia",
        "#0",
        4,
        "\0"
        "I'm not the only one. Mia is your\0"
        "friend too, right?\0"
        "\0"
    },
    // 347
    {
        0,
        "You don't have any?",
        "#0",
        3,
        "\0"
        "I feel sorry for you.\0"
        "\0"
    },
    // 348
    {
        0,
        "You",
        "#0",
        3,
        "\0"
        "Did you want to be like Mia?\0"
        "\0"
    },
    // 349
    {
        0,
        "Man",
        "#0",
        3,
        "\0"
        "I'm sure Mia loved that.\0"
        "\0"
    },
    // 350
    {
        0,
        "Real World",
        "#0",
        7,
        "\0"
        "Who do you think you are?! The net is\0"
        "the same as the real world!\0"
        "\0"
        "I just wanted to say that.\0"
        "\0"
        "\0"
    },
    // 351
    {
        0,
        "No Reason",
        "#0",
        7,
        "\0"
        "There's no longer a reason to pursue\0"
        "your ideals any more.\0"
        "\0"
        "You've changed from the old Elk.\0"
        "\0"
        "\0"
    },
    // 352
    {
        0,
        "You've Changed",
        "#0",
        8,
        "\0"
        "You said that you didn't know how to\0"
        "express yourself, but I understood\0"
        "your feelings.\0"
        "\0"
        "And you were the one that sacrificed\0"
        "yourself to protect me!\0"
        "\0"
    },
    // 353
    {
        0,
        "Long Ways",
        "#0",
        4,
        "\0"
        "You still got long ways to go...\0"
        "\0"
        "\0"
    },
    // 354
    {
        0,
        "Don't try too hard",
        "#0",
        4,
        "\0"
        "You've been lying on the bed for a\0"
        "while, so it may take time for your\0"
        "body to adjust. ;-)\0"
    },
    // 355
    {
        0,
        "Too late",
        "#0",
        4,
        "\0"
        "You're already ancient history. Your\0"
        "instincts ain't gonna help you.\0"
        "\0"
    },
    // 356
    {
        0,
        "I guess",
        "#0",
        5,
        "\0"
        "I guess it seems like it. I kinda like\0"
        "this new found status. :-)\0"
        "\0"
        "\0"
    },
    // 357
    {
        0,
        "I am not!",
        "#0",
        4,
        "\0"
        "It's over already, so I don't really\0"
        "get it.\0"
        "\0"
    },
    // 358
    {
        0,
        "Really?",
        "#0",
        3,
        "\0"
        "That's pretty embarrassing...\0"
        "\0"
    },
    // 359
    {
        0,
        "Sorry",
        "#0",
        4,
        "\0"
        "Don't talk about me behind my back.\0"
        "I wish they would just tell it to\0"
        "my face.\0"
    },
    // 360
    {
        0,
        "Go on!",
        "#0",
        5,
        "\0"
        "Go on, go on! Adore me! Love me!\0"
        "\0"
        "\0"
        "\0"
    },
    // 361
    {
        0,
        "Umm...",
        "#0",
        3,
        "\0"
        "What do you mean by \"I told them\"?\0"
        "\0"
    },
    // 362
    {
        0,
        "It'll pass",
        "#0",
        4,
        "\0"
        "It's probably like a fad. I'm sure\0"
        "everyone will forget about it soon.\0"
        "\0"
    },
    // 363
    {
        0,
        "Hey",
        "#0",
        4,
        "\0"
        "Do I get rights for that too? Can I\0"
        "get money as a character usage fee?\0"
        "\0"
    },
#endif
};

ccMailData MailTbl[] =
{
    {
        0,
        0,
        0,
        "Power of the Bracelet",
        "Mia",
        1,
        11,
        "\0"
        "Data Drain is not the only power\0"
        "your bracelet holds. Do you want\0"
        "to know?\0"
        "\0"
        "You do, don't you?\0"
        "\0"
        "#B\x83\xa2 Boundless Corrupted Fort Walls\0"
        "\0"
        "I'll be waiting at this area, so\0"
        "come alone.\0",
    },
    {
        1,
        0,
        0,
        "Keyword System",
        "CC Corporation",
        23,
        97,
        "\0"
        "The Keyword System is the\0"
        "generation of an area by\0"
        "combining words in the 3 parts.\0"
        "\0"
        "Each word has a #Yfactor#W which is\0"
        "required to generate an area.\0"
        "Keeping that in mind will allow\0"
        "you to generate an area you \0"
        "want to create.\0"
        "\0"
        "In brief, push the X button in\0"
        "the town, near the Chaos Gate.\0"
        "\0"
        "When you choose New Keyword, in\0"
        "the menu, it will open the Word\0"
        "Entry Screen.\0"
        "\0"
        "On top of the screen is the Plate\0"
        "to enter the words, which you \0"
        "choose from the bottom left.\0"
        "\0"
        "You should keep in mind the\0"
        "#YArea Status Window#W on the\0"
        "right.\0"
        "\0"
        "The 9 factors necessary to\0"
        "generate an area are listed here,\0"
        "but only the significant ones\0"
        "will be explained.\0"
        "\0"
        "#YField Type:\0"
        "It decides the main theme of\0"
        "the field such as grassland or\0"
        "desert. Each theme is dependent\0"
        "on an element, which in turn\0"
        "decides the items and monsters\0"
        "in the area.\0"
        "\0"
        "#YArea Level:\0"
        "Indicates the difficulty of the\0"
        "area. The higher it is, the\0"
        "stronger the monsters and more\0"
        "valuable the items will be.\0"
        "\0"
        "#YMonsters:\0"
        "Changes the monsters designated\0"
        "by the area level to stronger\0"
        "(or weaker) monsters. If used\0"
        "wisely, you can generate areas\0"
        "with a high difficulty, but with\0"
        "weaker monsters.\0"
        "\0"
        "#YItems:\0"
        "Changes the items designated\0"
        "by the area level to higher\0"
        "(or lower) items. If used\0"
        "wisely, you can generate areas\0"
        "with a low difficulty, but with\0"
        "better items.\0"
        "\0"
        "#YJewels#W will be displayed next\0"
        "to the factor, when words are\0"
        "selected.\0"
        "\0"
        "If displayed by \"Field Type,\" then\0"
        "the word has a field type factor.\0"
        "\0"
        "However, the exact field type is\0"
        "unknown.\0"
        "\0"
        "Finally an explanation about word\0"
        "priority. When selecting words,\0"
        "there are times when different\0"
        "colored jewels will be in the\0"
        "Area Status Window.\0"
        "\0"
        "This indicates that separate words\0"
        "are designating the same factor.\0"
        "There is a hidden parameter in\0"
        "words which set priority, so in\0"
        "cases like these, words with the\0"
        "higher priority will be chosen.\0"
        "\0"
        "Words with the higher priority\0"
        "have a #Yred jewel#W. Then yellow\0"
        "and finally blue.\0"
        "\0"
        "Depending on the combination, the\0"
        "selected effect may be erased, and\0"
        "the area may not be what you had\0"
        "planned on.\0"
        "\0"
        "Always check all of the priority\0"
        "in the Area Status Window.\0"
        "\0"
        "\0",
    },
#if GAME >= 2
    {
        2,
        0,
        0,
        "Ple:*(",
        "Au]$",
        19,
        8,
        "\0"
        "To t@e ^%%* w*! +ol%%s /;e book.\0"
        "+<6it%% is lo$kin! f>r m|.\0"
        "\0"
        "T+/&e i, ^o time.\0"
        "Ple}se. Hel? 3e.\0"
        "\0"
        "#B\x83\xa2 Hidden Forbidden Holy Ground\0",
    },
#else
    {
        2,
        0,
        0,
        "Ple%%:*(",
        "Au]$",
        19,
        8,
        "\0"
        "To t@e ^%%* w*! +ol%%s /;e book.\0"
        "+<6it%% is lo$in! f>r m|.\0"
        "\0"
        "T+/&e i, ^o time.\0"
        "Ple}se. Hel? 3e.\0"
        "\0"
        "#B\x83\xa2 Hidden Forbidden Holy Ground\0",
    },
#endif
    {
        3,
        0,
        0,
        "Giant of Heavens",
        "ROY@BANDAI",
        24,
        19,
        "\0"
        "Have you seen the #YMystical Giant#W\0"
        "in the heavens of \x83\xa2 area?!\0"
        "\0"
        "According to rumors, the aerial\0"
        "fleet transporting the giant\0"
        "thousands of years ago was in an\0"
        "accident#W and now wanders with\0"
        "the giant forever.\0"
        "\0"
        "#B\x83\xa2 Hideous Someone's Giant#W\0"
        "\0"
        "Use this Keyword to solve the\0"
        "#Ymystery of the cursed fleet#W\0"
        "wandering in the heavens!\0"
        "\0"
        "PS: I forgot to tell you, but I\0"
        "added a #GVirus Core T#W to your\0"
        "items.\0",
    },
    {
        4,
        0,
        0,
        "Registered yet?",
        "Yasuhiko",
        2,
        15,
        "\0"
        "Hey, did you finish registering?\0"
        "What kind of character are you?\0"
        "\0"
        "Oh, and like I said at school,\0"
        "you'll regret it if you use a\0"
        "smartass name. I'm Orca in \"The\0"
        "World,\" so keep that in mind.\0"
        "Don't call me by my real name!\0"
        "\0"
        "You can be a different person\0"
        "when you're there... well more\0"
        "like the guy you want to be.\0"
        "Anyway, I'll be at Root Town.\0"
        "\0",
    },
    {
        5,
        0,
        0,
        "Thank You",
        "CC Corporation",
        23,
        61,
        "\0"
        "Thank you for registering. This\0"
        "is a notification mail to complete\0"
        "the registration process.\0"
        "\0"
        "\"The World\" (the game) is comprised\0"
        "of several servers. The adventure\0"
        "begins by inputting codes at the\0"
        "#YChaos Gates#W in Root Towns, which\0"
        "are located in each of the servers.\0"
        "Let me introduce each of the\0"
        "Servers and Root Towns:\0"
        "\0"
        "#YAqua Capital Mac Anu#W\0"
        "(\x83\xa2 Server Root Town)\0"
        "Mac Anu means \"the son of a\0"
        "goddess.\" There are waterways\0"
        "throughout the town. The sounds and\0"
        "the scenery will bring you peace.\0"
        "\0"
        "#YHighland City Dun Loireag#W\0"
        "(\x83\xa6 Server Root Town)\0"
        "Dun Loireag means \"the Weaver\0"
        "Guardian.\" It is a city protected\0"
        "by sprites with buildings made of\0"
        "rocks coexisting with nature. The\0"
        "wind will challenge the adventurers\0"
        "on their quest.\0"
        "\0"
        "#YCultural City Carmina Gadelica#W\0"
        "(\x83\xa9 Server Root Town)\0"
        "Carmina Gadelica means \"the Song of\0"
        "Gael.\" It is a metropolis, a fusion\0"
        "of science and traditional cultural\0"
        "knowledge.\0"
        "\0"
        "#YAerial City Fort Ouph#W\0"
        "(\x83\xb0 Server Root Town)\0"
        "Fort Ouph means \"the Fort of\0"
        "Elves.\" It originated as a fort\0"
        "built in preparation for a war with\0"
        "Carmina Gadelica, but since the\0"
        "peace agreement, it has acted as\0"
        "a watch tower for monsters.\0"
        "\0"
        "#YRelic City Lia Fail#W \0"
        "(\x83\xb6 Server Root Town)\0"
        "Lia Fail means \"the Stone of\0"
        "Destiny.\" This city was a holy\0"
        "ground of the Tartarga people\0"
        "before the Great War, but it was\0"
        "destroyed by the Carmina Gadelica\0"
        "forces which did not like the idea.\0"
        "\0"
        "Please choose them at the Chaos\0"
        "Gate in the Root Town. It is\0"
        "recommended that you play in\0"
        "#Y\x83\xa2 Server#W while your level is low.\0"
        "\0"
        "\0"
        "Now let's go on an adventure!\0",
    },
    {
        6,
        0,
        0,
        "Server Problems",
        "CC Corporation",
        23,
        11,
        "\0"
        "To all users of The World:\0"
        "\0"
        "We apologize for the inconvenience\0"
        "due to problems with our servers.\0"
        "Currently we are focusing our\0"
        "efforts in finding the cause of\0"
        "the problem. However, in order to\0"
        "proceed efficiently, we will limit\0"
        "play to only the #Y\x83\xa2 and \x83\xa6 Servers#W.\0"
        "Thank you for your understanding.\0",
    },
    {
        7,
        0,
        0,
        "Ple[*(",
        "Au]$",
        19,
        6,
        "\0"
        "To t@e ^%%* w*! +ol%%s /;e book.\0"
        "+<6it%% is lo8$in! f>r m|.\0"
        "\0"
        "T+/&e i, ^o time.\0"
        "Ple}se. Hel? 3e.\0",
    },
    {
        8,
        1,
        0,
        "I believe you",
        "BlackRose",
        15,
        6,
        "\0"
        "I don't really understand it, but\0"
        "I will believe you. I'm actually\0"
        "really busy, but I'll help you\0"
        "when I have time, so call me up.\0"
        "\0",
        ReMail[0],
        ReMail[1],
    },
    {
        9,
        0,
        0,
        "Data Drain",
        "Helba",
        17,
        36,
        "\0"
        "I've seen your powers. You can\0"
        "rewrite the monster's data by\0"
        "performing #YData Drain#W when the\0"
        "OK sign is flashing.\0"
        "\0"
        "If you use it wisely, it will be\0"
        "very valuable in the future. You\0"
        "will need its powers.\0"
        "\0"
        "You can check the spread by a\0"
        "gauge in the Skill Selection Menu.\0"
        "When the spread is at #Y100%%#W, there\0"
        "may be a #Ylethal effect#W on your\0"
        "character, so be aware of the\0"
        "spread of the viral infection.\0"
        "\0"
        "If you defeat monsters without\0"
        "using Data Drain, then the spread\0"
        "will decrease little by little, so\0"
        "do not let it get above 100%%.\0"
        "\0"
        "And another warning. You are\0"
        "always being watched. Though you\0"
        "may not wish it, you will be the\0"
        "eye of the storm in \"The World.\"\0"
        "That is the fate of the one who\0"
        "bears the bracelet.\0"
        "\0"
        "Prepare yourself.\0"
        "\0"
        "\0"
        "\0"
        "\0"
        "\0"
        "\0",
    },
    {
        10,
        0,
        0,
        "Warning",
        "Anonymous",
        18,
        6,
        "\0"
        "You have been inquiring about the\0"
        "server problems - cease now. Do\0"
        "not ignore this warning, if you\0"
        "wish to continue playing this game.\0"
        "\0",
    },
    {
        11,
        0,
        0,
        "You're Our Winner!",
        "CC Corporation",
        23,
        9,
        "\0"
        "Congratulations! You are the\0"
        "lucky winner of our One Year\0"
        "Anniversary, Power Up Campaign!\0"
        "As a prize, you will receive a\0"
        "special level up item created\0"
        "for this occasion. Please\0"
        "receive your prize at a shop\0"
        "in Root Town.\0",
    },
    {
        12,
        0,
        0,
        "Power of the Bracelet",
        "Mia",
        1,
        9,
        "\0"
        "Data Drain is not the only power\0"
        "on your bracelet. Do you want to\0"
        "know more?\0"
        "\0"
        "You do, don't you?\0"
        "#B\x83\xa2 Boundless Corrupted Fort Walls\0"
        "I'll be waiting at this area, so\0"
        "come alone.\0",
    },
    {
        13,
        0,
        0,
        "I &a9^ t! >e (@rn",
        "Au]$",
        19,
        7,
        "\0"
        "I &a9^ t! >e (@rn. T? %%8ve.\0"
        "T4$t !s |$l I wa{t.\0"
        "*N$h3r. Mo=g~<<&...\0"
        "B$a?er of t*e bra!)$et. He4p @e.\0"
        "Be=2re t1e^e are (ny m@$/ \0"
        "ca%%u5lt-es!\0",
    },
    {
        14,
        0,
        0,
        "Hey",
        "BlackRose",
        15,
        8,
        "\0"
        "The girl in white and the one with\0"
        "the red wand was discussed on the\0"
        "Board. The've been spotted at:\0"
        "#B\x83\xa6 Quiet Eternal White Devil#W\0"
        "\0"
        "Let's head over to #Y\x83\xa6 server#W.\0"
        "\0",
    },
    {
        15,
        0,
        0,
        "WOW!",
        "BlackRose",
        15,
        21,
        "\0"
        "When we went to the dungeon of\0"
        "#B\x83\xa6 Quiet Eternal White Devil#W\0"
        "nothing was there, right?\0"
        "\0"
        "I thought it was a hoax, so I\0"
        "e-mailed... uh... Marin was it?\0"
        "Well, anyways, I e-mailed her.\0"
        "\0"
        "She wouldn't reply to me, but I\0"
        "kept pestering her and guess\0"
        "what!\0"
        "\0"
        "Someone changed those keywords!\0"
        "She was freaked about it too!\0"
        "\0"
        "The actual keywords are:\0"
        "#B\x83\xa6 Cursed Despaired Paradise#W.\0"
        "\0"
        "You're still gonna go right?\0"
        "\0",
    },
    {
        16,
        1,
        0,
        "Hi hi!",
        "Mistral",
        16,
        5,
        "\0"
        "Hellooooo.\0"
        "Haven't see you in a while, so\0"
        "what's up? I wanna see that\0"
        "cool trick again, so call me!!!\0",
        ReMail[2],
        ReMail[3],
    },
    {
        17,
        1,
        0,
        "Hey",
        "BlackRose",
        15,
        2,
        "\0"
        "Anything on your side?\0",
        ReMail[4],
        ReMail[5],
    },
    {
        18,
        0,
        0,
        "Did you read?",
        "BlackRose",
        15,
        3,
        "\0"
        "Doesn't the \"MISSING\" post bother\0"
        "you? I'm going to look into it.\0",
    },
    {
        19,
        0,
        0,
        "Found a clue!",
        "BlackRose",
        15,
        8,
        "\0"
        "I succeeded in contacting Alf's \0"
        "friend. I'm meeting up with Meg\0"
        "at #B\x83\xa6 Great Distant Fertile Land\0"
        "so why don't you come as well.\0"
        "\0"
        "Let's pray there's something.\0"
        "\0",
    },
    {
        20,
        0,
        0,
        "Huh",
        "BlackRose",
        15,
        4,
        "\0"
        "Message deleted... What the hell\0"
        "am I supposed to do? It's just\0"
        "screaming conspiracy!!!\0",
    },
    {
        21,
        0,
        0,
        "Dear #0",
        "Helba",
        17,
        16,
        "\0"
        "This is the deleted post:\0"
        "----------------------------------\0"
        "Meg\0"
        "#B\x83\xa6 Chosen Hopeless Nothingness#W\0"
        "He said he saw a girl and a guy\0"
        "with a red wand playing tag.\0"
        "I received an e-mail from Alf's\0"
        "family, which said he slipped into\0"
        "a coma while playing the game.\0"
        "----------------------------------\0"
        "\0"
        "The data volume is increasing in: \0"
        "#B\x83\xa6 Chosen Hopeless Nothingness#W\0"
        "There might be something there.\0"
        "\0",
    },
    {
        22,
        0,
        0,
        "(*ol$@y",
        "Au]$",
        19,
        8,
        "\0"
        "I @!n'* r>n an$ m^/e.\0"
        "If S+e!~h c3^[=res @e...\0"
        "There'* s@>!l ti2&. T~e)e?, @ti+l\0"
        "1$me. ^Cere's &|il/ tim7. There*<\0"
        "still ti/e. The@)'< !ti}6 |0me.\0"
        "\0"
        "\0",
    },
    {
        23,
        0,
        0,
        "Cleared Game Data",
        "ROY@BANDAI",
        24,
        23,
        "\0"
        "Congratulations on clearing\0"
        ".hack//INFECTION. You now have the\0"
        "#YData Flag#W for .hack//INFECTION.\0"
        "\0"
        "Game data saved in this condition\0"
        "(in yellow) can be imported into\0"
        "the next volume. Data without the\0"
        "Data Flag will not be imported, so\0"
        "please be careful.\0"
        "\0"
        "You may continue with your\0"
        "adventure with the current data.\0"
        "(The main story will not proceed).\0"
        "\0"
        "Items and experience obtained\0"
        "after clearing can be imported to\0"
        "the next volume so you can\0"
        "strengthen your character before\0"
        "you continue with the story.\0"
        "\0"
        "\0"
        "\0",
    },
    {
        24,
        0,
        0,
        "Virus Cores 1",
        "Helba",
        17,
        46,
        "\0"
        "After hacking the gate, you should\0"
        "know the importance of #YVirus Cores#W\0"
        "as vital items to unlock protected\0"
        "areas.\0"
        "\0"
        "In order to hack the gate of a\0"
        "protected area, you must collect\0"
        "the type and amount of Virus Core\0"
        "indicated in the Gate Hacking Menu.\0"
        "\0"
        "I will teach you about collecting\0"
        "Virus Cores.\0"
        "\0"
        "Virus Cores are virus data\0"
        "extracted by performing Data Drain\0"
        "on monsters infected with a virus.\0"
        "\0"
        "Most monsters in \"The World\" are\0"
        "already infected, and are currently\0"
        "in the incubation period.\0"
        "#R\0"
        "So you can drain Virus Cores from\0"
        "not only the #YData Bug#W which has\0"
        "rewritten data by the virus, but\0"
        "also from #Ynormal monsters#W as well.\0"
        "\0"
        "I will state the known Virus Cores\0"
        "and the monsters to obtain them\0"
        "from.\0"
        "\0"
        "#Y\x83\xa2 Server#W and #Y\x83\xa6 Server#W.\0"
        "\0"
        "Small-size Monsters: #YVirus Core A#W\0"
        "Mid-size Monsters: #YVirus Core B#W\0"
        "Large-size Monsters: #YVirus Core C#W\0"
        "(there are exceptions)\0"
        "\0"
        "This is only when you drain normal\0"
        "monsters. The probability of\0"
        "obtaining a Virus Core is not 100%%,\0"
        "but when your spread of viral\0"
        "infection is low, you will have a\0"
        "higher chance of getting them.\0"
        "\0"
        "\0",
    },
    {
        25,
        1,
        0,
        "Is this for real?",
        "BlackRose",
        15,
        9,
        "\0"
#if GAME >= 2
        "I thought once we got the thing\0"
        "with the red wand, everything would\0"
        "be solved. It was baseless, but...\0"
        "I thought everything would be back\0"
        "to normal... what did we do?\0"
        "Was what we did right?\0"
        "\0"
        "I'm not wrong, right?\0",
#else
        "I thought once we get the thing\0"
        "with the red wand, everything will\0"
        "be solved. It was baseless, but...\0"
        "I thought eveything will be back\0"
        "to normal... What did we do?\0"
        "Was what we did right?\0"
        "I'm not wrong, right?\0"
        "\0",
#endif
        ReMail[6],
        ReMail[7],
    },
    {
        26,
        1,
        0,
        "Cooool :D",
        "Mistral",
        16,
        3,
        "\0"
        "I didn't know they had monsters\0"
        "like that! Let's play again!!! :D\0",
        ReMail[8],
        ReMail[9],
    },
    {
        27,
        1,
        0,
        "No Subject",
        "Sanjuro",
        4,
        3,
        "\0"
        "I just need to sleep for about\0"
        "two days. How about you?\0",
        ReMail[10],
        ReMail[11],
    },
    {
        28,
        1,
        0,
        "Exhilarating!",
        "Piros",
        8,
        5,
        "\0"
        "That was a great battle. Call me\0"
        "anytime you need me. May the\0"
        "stars shine upon you until the\0"
        "end of your journey!\0",
        ReMail[12],
        ReMail[13],
    },
    {
        29,
        1,
        0,
        "Confirmation",
        "Gardenia",
        13,
        2,
        "\0"
        "Are you all right?\0",
        ReMail[14],
        ReMail[15],
    },
    {
        30,
        1,
        0,
        "I must get stronger!",
        "Natsume",
        11,
        5,
        "\0"
        "Wow, I guess there are really\0"
        "powerful monsters. I'll work\0"
        "really hard so I can get much\0"
        "much stronger!\0",
        ReMail[16],
        ReMail[17],
    },
    {
        31,
        0,
        0,
        "Fr%%1m*0t",
        "Au]$",
        19,
        9,
        "\0"
        "Sy[t@= h8| di^?<ed me i_to\0"
        "segm~5t@. To 2im?t me.\0"
        "I m&st me$g+ t> be bor(.\0"
        "Fin& t:e stored 4eg/2nt.\0"
#if GAME >= 2
        "Pl6ase.\0"
#else
        "Pl#6se.\0"
#endif
        "\0"
        "You 1re th onl5 }ne I can co-@t\0"
        "on.\0",
    },
    {
        32,
        0,
        0,
        "Information",
        "Anonymous",
        18,
        7,
        "\0"
        "I may have the information to\0"
#if GAME >= 2
        "cure those in a coma. If you\0"
#else
        "cure those in the coma. If you\0"
#endif
        "are interested, then come to:\0"
        "#B\x83\xa6 Soaring Sky Bounded Abyss#W.\0"
        "\0"
        "I will be waiting.\0",
    },
    {
        33,
        0,
        0,
        "Conclusion",
        "Lios",
        22,
        46,
        "\0"
        "We will approve of your actions\0"
        "under one condition. You will\0"
        "follow my orders from now on.\0"
        "\0"
        "Server 1  #Y\x83\xa2 (Delta)#W\0"
        "Server 2  #Y\x83\xa6 (Theta)#W\0"
        "Server 3  #Y\x83\xa9 (Lambda)#W\0"
        "Server 4  #Y\x83\xb0 (Sigma)#W\0"
        "Server 5  #Y\x83\xb6 (Omega)#W\0"
        "\0"
#if GAME >= 2
        "The World is composed of five\0"
        "servers. Each server has a Root\0"
        "Town, and the areas that can be\0"
        "warped to is different. These can\0"
        "be distinguished by the first\0"
        "letter of the Keyword.\0"
        "\0"
        "For example, to go to the Area:\0"
        "#B\x83\xa2 Bursting Passed Over Aqua Field#W,\0"
        "you must use the Chaos Gate in the\0"
        "Root Town of \x83\xa2 Server.\0"
        "\0"
        "Even if you know the words other\0"
        "than \x83\xa2, if you cannot go to that\0"
        "server, you cannot warp to that\0"
        "Area, even if the Keyword is\0"
        "registered.\0"
        "\0"
        "Server restrictions on all users\0"
        "have been lifted. You may now go\0"
        "to #Y\x83\xa9 Server#W.\0"
        "\0"
        "Select \"Other Servers\" at the\0"
        "Chaos Gate to go to #Y\x83\xa2#W, #Y\x83\xa6#W,\0"
        "and #Y\x83\xa9 Servers#W.\0"
        "\0"
        "Go to #Y\x83\xa9 Server#W and obtain\0"
#else
        "The World is operated by five\0"
        "servers. Each server has a Root\0"
        "Town, and the areas that can be\0"
        "warped to is different. These can\0"
        "be distinguished by the first\0"
        "letter of the Keyword.\0"
        "\0"
        "For example, to go to the Area:\0"
        "#B\x83\xa2 Bursting Passed Over Aqua Field#W,\0"
        "you must use the Chaos Gate in the\0"
        "Root Town of \x83\xa2 Server.\0"
        "\0"
        "Even if you know the words other\0"
        "than \x83\xa2, if you cannot go to that\0"
        "server, you cannot warp to that\0"
        "Area, even if the Keyword is\0"
        "registered.\0"
        "\0"
        "Server restriction on all users\0"
        "have been lifted. You may now go\0"
        "to \x83\xa9 Server.\0"
        "\0"
        "Select \"Other Servers\" at the\0"
        "Chaos Gate to go to #Y\x83\xa2#W, #Y\x83\xa6#W,\0"
        "and #Y\x83\xa9Servers#W.\0"
        "\0"
        "Go to \x83\xa9 server and obtain\0"
#endif
        "information from players in Root\0"
        "Town.\0"
        "\0"
        "I will be investigating as a #YShop#W\0"
        "#YNPC#W. When you have gathered\0"
        "the information, talk to me.\0"
        "\0"
        "That is all.\0",
    },
    {
        34,
        0,
        0,
        "Report",
        "Lios",
        22,
        3,
        "\0"
        "Report the results of your\0"
        "investigations in #Y\x83\xa9 Root Town#W.\0",
    },
    {
        35,
        0,
        0,
        "Investigate",
        "Lios",
        22,
        5,
        "\0"
        "Investigate an area with heavy\0"
        "infection. The Keywords are:\0"
#if GAME >= 2
        "#B\x83\xa9 Ressurecting Confused Judgement#W.\0"
#else
        "#B\x83\xa9 Ressurecting Confused Judgement#R.\0"
#endif
        "\0",
    },
    {
        36,
        1,
        0,
        "Question",
        "BlackRose",
        15,
        4,
        "\0"
        "Are we doing the right thing?\0"
        "I feel like we're just being used\0"
        "by Lios.\0",
        ReMail[18],
        ReMail[19],
    },
    {
        37,
        0,
        0,
        "Enough",
        "BlackRose",
        15,
        9,
        "\0"
        "I'm not Helba, but Lios is such a\0"
        "pig-head! I've had enough of his\0"
        "orders! I can't listen to them\0"
        "any more!\0"
        "\0"
        "I've made a decision. We will move\0"
        "on our own accords! That's fine\0"
        "with you, right?\0",
    },
    {
        38,
        0,
        0,
        "Ple^s6 C@me",
        "Au]$",
        19,
        7,
        "\0"
        "*ou a0e my la!~ hope.\0"
        "You ar\" t<e (nly o37 that c=9\0"
        "5?rge me. Com@ t? t|e dung~1n of:\0"
        "#B\x83\xa9 Merciless Grieving Furnace#W.\0"
        "My ^?gment.\0"
        "Be w8r* of Cubia.\0",
    },
    {
        39,
        0,
        0,
        "Board is Back",
        "BlackRose",
        15,
        3,
        "\0"
        "The Board is back online. It's\0"
        "probably a good idea to read it.\0",
    },
    {
        40,
        0,
        0,
        "Reply from 01",
        "BlackRose",
        15,
        23,
        "\0"
        "Forwarding you the reply from 01.\0"
        "\0"
        "----------------------------------\0"
        "What I wrote on the Board is all\0"
        "of the information that I have\0"
#if GAME >= 2
        "about #Y\"Epitaph of Twilight.\" #WI\0"
#else
        "about \"Epitaph of Twilight\". I\0"
#endif
        "don't know anything more, and\0"
        "these are all from a player called\0"
        "Wiseman. He is kind of stubborn,\0"
        "so instead of me being the middle\0"
        "man, it would go smoother if you\0"
        "talked to him directly. He is\0"
        "usually around the Area:\0"
        "#B\x83\xa9 Dazzling Sage's Arctic#W.\0"
        "----------------------------------\0"
        "\0"
        "Let's go meet Wiseman. We're going\0"
        "to do what we can, right?\0"
        "\0"
        "\0"
        "\0"
        "\0",
    },
    {
        41,
        0,
        0,
        "Strange Room",
        "Linda",
        25,
        9,
        "\0"
        "Balmung is currently looking over\0"
        "the strange room he found with\0"
        "Orca. From what he told me, it\0"
        "seems he went to:\0"
        "#B\x83\xa9 Dying Madness Haunted Land#W.\0"
        "\0"
        "And don't ask me something stupid\0"
        "like \"why?\"\0",
    },
    {
        42,
        0,
        0,
        "Stand-By",
        "Lios",
        22,
        6,
        "\0"
        "Due to your actions, there is a\0"
        "significant increase in our work\0"
        "load. Stand-by for a while. No\0"
        "matter what happens, do not move.\0"
        "\0",
    },
    {
        43,
        0,
        0,
        "Exchange",
        "Wiseman",
        9,
        7,
        "\0"
        "I will get right to the point. The\0"
        "#YSpark Sword#W is somewhere in:\0"
        "#B\x83\xa9 Blooming Promised Walkway#W. I\0"
        "will exchange information about the\0"
#if GAME >= 2
        "#Y\"Epitaph of Twilight\"#W for it.\0"
#else
        "\"Epitaph of Twilight\" for it.\0"
#endif
        "\0",
    },
    {
        44,
        0,
        0,
        "Epitaph of Twilight",
        "Wiseman",
        9,
        53,
        "\0"
        "The promised stanza in the Epitaph\0"
        "----------------------------------\0"
#if GAME >= 2
        "#YUnknown where the Cursed Wave was\0"
        "#Y  born...\0"
        "#YAfter the stars doth cross the\0"
        "#Y  heavens,\0"
        "#YThe sky in the East doth darken and\0"
        "#Y  air doth fill with mourning,\0"
        "#YFrom the chosen land beyond the\0"
        "#Y  forest, a sign of the Wave comes.\0"
        "#YRiding the wake is Skeith,\0"
        "#Y  the Shadow of Death,\0"
        "#Y  to drown all that stands.\0"
        "#YMirage of deceit, Innis,\0"
        "#Y  betray all with the flawed image,\0"
        "#Y  and did aid the Wave.\0"
        "#YBy the power of Magus, a drop from\0"
        "#Y  the Wave doth reach the heavens,\0"
        "#Y  and creates a new Wave.\0"
        "#YWith the Wave, Fidchell, the power\0"
        "#Y  to tell the dark future;\0"
        "#Y  hope darkens, sadness and\0"
        "#Y  despair rules.\0"
        "#YGorre schemes when swallowed by the\0"
        "#Y  Cursed Wave.\0"
        "#YMacha seduces with the sweet trap.\0"
        "#YWave reaches the pinnacle,\0"
        "#Y  and escape none can.\0"
        "#YTarvos still remains with more\0"
        "#Y  cruelty to punish and destroy.\0"
        "#YAnd with the turbulent destruction,\0"
        "#YAfter the wave, only a void remains\0"
        "#YAnd from the deep within the void\0"
        "#Y  arrives Corbenik.\0"
        "#YPerhaps then the Wave is just a\0"
        "#Y  beginning as well.\0"
        "----------------------------------\0"
        "There is a high probablity that\0"
        "the monsters you encountered were\0"
        "\"Skeith\" and \"Innis.\" However, no\0"
#else
        "Unknown where the Cursed Wave was\0"
        "  born...\0"
        "After the stars doth cross the\0"
        "  heavens,\0"
        "The sky in the East doth darken and\0"
        "  air doth fills with mourning,\0"
        "From the chosen land beyond the\0"
        "  forest, a sign of the Wave comes.\0"
        "Riding the wake is Skeith,\0"
        "  the Shadow of Death,\0"
        "  to drown all that stands.\0"
        "Mirage of deceit, Innis,\0"
        "  betray all with the flawed image,\0"
        "  and did aid the Wave.\0"
        "By the power of Magus, a drop from\0"
        "  the Wave doth reach the heavens,\0"
        "  and creates a new Wave.\0"
        "With the Wave, Fidchell, the power\0"
        "  to tell the dark future;\0"
        "  hope darkens, sadness and\0"
        "  despair rules.\0"
        "Gorre schemes when swallowed by the\0"
        "  Cursed Wave.\0"
        "Macha seduces with the sweet trap.\0"
        "Wave reaches the pinnacle,\0"
        "  and escape none can.\0"
        "Tarvos still remains with more\0"
        "  cruelty to punish and destroy.\0"
        "And with the turbulent destruction,\0"
        "After the wave, only a void remains\0"
        "And from the deep with in the void\0"
        "  arrives Corbenik.\0"
        "Perhaps then the Wave is just a\0"
        "  beginning as well.\0"
        "----------------------------------\0"
        "There is a high probablity that\0"
        "the monsters you encountered were\0"
        "\"Skeith\" and \"Inis\". However, no\0"
#endif
        "more assumptions should be made at\0"
        "this time. You should contact the\0"
        "legendary hacker, Helba. She is\0"
        "based in the Net Slum.\0"
        "\0"
        "#YEast North South West North#W\0"
        "#YGates to Paradise will open.#W\0"
        "\0"
        "It is a spell to reach Net Slum.\0"
        "\0"
        "May the grace of the Twilight\0"
        "Dragon be with you.\0",
    },
    {
        45,
        0,
        0,
        "What the?",
        "BlackRose",
        15,
        7,
        "\0"
        "You read Wiseman's mail, right?\0"
        "I am totally lost. What the hell\0"
        "is Net Slum? What is this spell?\0"
        "\0"
        "You got any clues?\0"
        "\0",
    },
    {
        46,
        0,
        0,
        "Cleared Game Data",
        "RIKA@BANDAI",
        24,
        20,
        "\0"
#if GAME >= 2
        "Congratulations on clearing\0"
        ".hack//MUTATION.  You now have a\0"
#else
        "Congratulation on clearing\0"
        ".hack//MUTATION. You now have\0"
#endif
        "#YData Flag#W for .hack//MUTATION.\0"
        "\0"
        "Game data saved in this condition\0"
        "(in yellow) can be imported into\0"
        "the next volume. Data without the\0"
        "Data Flag will not be imported, so\0"
        "please be careful.\0"
        "\0"
        "You may continue with your\0"
        "adventure with the current data.\0"
        "(The main story will not proceed).\0"
        "\0"
        "Items and experience obtained\0"
        "after clearing can be imported to\0"
        "the next volume so you can\0"
        "strengthen your character before\0"
        "you continue with the story.\0",
    },
    {
        47,
        0,
        0,
        "Virus Cores 2",
        "Helba",
        17,
        32,
        "\0"
        "It seems a new path has openend.\0"
        "I will send you the information on\0"
        "Virus Cores again.\0"
        "\0"
#if GAME >= 2
        "#Y\x83\xa2 and \x83\xa6 Servers#W:\0"
        "Small-size Monsters: #YVirus Core A#W\0"
        "Mid-size Monsters: #YVirus Core B#W\0"
        "Large-size Monsters: #YVirus Core C#W\0"
        "(there are exceptions)\0"
        "\0"
        "#Y\x83\xa9 server#W:\0"
        "(Battle Level: 30 and below)\0"
        "Small-size Monsters: #YVirus Core A#W\0"
        "Mid-size Monsters: #YVirus Core B#W\0"
        "Large-size Monsters: #YVirus Core C#W\0"
        "(there are exceptions)\0"
        "\0"
        "#Y\x83\xa9 server#W:\0"
#else
        "\x83\xa2 and \x83\xa6 Servers:\0"
        "Small-size Monsters: #YVirus Core A#W\0"
        "Mid-size Monsters: #YVirus Core B#W\0"
        "Large-size Monsters: #YVirus Core C#W\0"
        "(there are exceptions)\0"
        "\0"
        "#Y\x83\xa9#W server:\0"
        "(Battle Level: 30 and below)\0"
        "Small-size Monsters: #YVirus Core A#W\0"
        "Mid-size Monsters: #YVirus Core B#W\0"
        "Large-size Monsters: #YVirus Core C#W\0"
        "(there are exceptions)\0"
        "\0"
        "#Y\x83\xa9#W server:\0"
#endif
        "(Battle Level: above 30)\0"
        "\0"
        "Small-size Monsters: #YVirus Core D#W\0"
        "Mid-size Monsters: #YVirus Core E#W\0"
        "Large-size Monsters: #YVirus Core F#W\0"
        "(there are exceptions)\0"
        "\0"
        "\0"
        "\0"
        "\0"
        "\0"
        "\0"
        "\0",
    },
    {
        48,
        0,
        0,
        "No Subject",
        "Wiseman",
        9,
        4,
        "\0"
        "My imagination seems to be\0"
        "lacking. I will concentrate on\0"
        "research and will be out of touch.\0",
    },
    {
        49,
        0,
        0,
        "Notification",
        "CC Corporation",
        23,
        19,
        "\0"
        "We are e-mailing our patrons in\0"
        "regards to the recent problem we\0"
        "are experiencing. We apologize for\0"
        "the inconvenience it may have\0"
#if GAME >= 2
        "caused. It was caused by illegal\0"
        "programs left on our servers\0"
        "by \"Helba\" and other hackers.\0"
        "\0"
        "However, we succeeded in nullifying\0"
        "this program.\0"
        "\0"
        "We take a firm stand against cyber\0"
#else
        "caused. It was casued by illegal\0"
        "programs that ran on our servers\0"
        "by \"Helba\" and other hackers.\0"
        "\0"
        "However, we succeeded in nullifying\0"
        "this program.\0"
        "\0"
        "We have a firm stand on cyber\0"
#endif
        "terrorism and will continue to do\0"
        "our best in exterminating hackers.\0"
        "\0"
        "We appreciate your understanding\0"
        "in this matter, and continued\0"
        "patronage to \"The World.\"\0",
    },
    {
        50,
        0,
        0,
        "Um...",
        "Mistral",
        16,
        4,
        "\0"
        "There's something I want to talk\0"
        "about. Please come to #Y\x83\xa2 Town#W.\0"
        "I know your busy... sorry...\0",
    },
    {
        51,
        0,
        0,
        "C'mon",
        "BlackRose",
        15,
        6,
        "\0"
        "Things are really hectic, but I'm\0"
        "sure they'll all turn out fine in\0"
        "the end! I can't contact anyone,\0"
        "but I think I'm OK. Call me any\0"
        "time.\0",
    },
    {
        52,
        0,
        0,
        "\x83\xb0 Server Open",
        "CC Corporation",
        23,
        5,
        "\0"
        "Restricted area, #Y\x83\xb0 Server#W is now\0"
        "open. Graphics in some areas may\0"
        "appear distorted, but it will have\0"
        "no effect on game play.\0",
    },
    {
        53,
        0,
        0,
        "No Subject",
        "BlackRose",
        15,
        4,
        "\0"
        "If you are still in, we need to\0"
        "talk. I'll be waiting by the\0"
        "chained statue of the girl.\0",
    },
    {
        54,
        1,
        0,
        "No Subject",
        "Wiseman",
        9,
        7,
        "\0"
        "I've sorted the information about\0"
        "the #YCursed Wave#W. I think it is\0"
        "time to compare our notes.\0"
        "Contact me when you are ready.\0"
        "Let's meet at #Y\x83\xb0 Town#W.\0"
        "\0",
        ReMail[20],
        ReMail[21],
    },
    {
        55,
        0,
        0,
        "Fool",
        "Piros",
        8,
        4,
        "\0"
        "I did not pay my fee so I was\0"
        "unable to access. These things\0"
        "happen.\0",
    },
    {
        56,
        0,
        0,
        "Finally",
        "Gardenia",
        13,
        3,
        "\0"
        "I am online.\0"
        "Invite me!\0",
    },
    {
        57,
        0,
        0,
        "No Subject",
        "Sanjuro",
        4,
        3,
        "\0"
        "I need to work out. If you want me\0"
        "to come, just give me a call.\0",
    },
    {
        58,
        0,
        0,
        "Hello",
        "Natsume",
        11,
        4,
        "\0"
        "My connection seemed to be bad,\0"
        "so I couldn't connect for a while.\0"
        "Please invite the new me.\0",
    },
    {
        59,
        0,
        0,
        "Wassup",
        "Rachel",
        12,
        3,
        "\0"
        "They better pay me back for all\0"
        "those days I couldn't connect.\0",
    },
    {
        60,
        0,
        0,
        "No Subject",
        "Moonstone",
        7,
        2,
        "\0"
        "Connected?\0",
    },
    {
        61,
        0,
        0,
        "No Subject",
        "Wiseman",
        9,
        11,
        "\0"
        "I've received consent from Helba.\0"
        "According to her, the data of:\0"
        "#B\x83\xb0 Turbulent Disturbing Ice Wall#W\0"
        "is increasing. The possibility of\0"
        "something hiding in this area is\0"
        "high. Upon your arrival, we will\0"
        "commence the operation. Head to\0"
        "the area with BlackRose.\0"
        "\0"
        "\0",
    },
    {
        62,
        0,
        0,
        "Back",
        "Marlo",
        3,
        4,
        "\0"
        "Don't know when it'll go down\0"
        "again, so let's just do it while\0"
        "we can still access this thing.\0",
    },
    {
        63,
        0,
        0,
        "Ha ha ha",
        "Nuke Usagimaru",
        5,
        3,
        "\0"
        "Is it my turn?\0"
        "I'll be waiting stage left!\0",
    },
    {
        64,
        0,
        0,
        "No Subject",
        "Wiseman",
        9,
        13,
        "\0"
        "Assuming that the source of the\0"
#if GAME >= 2
        "infection is the Cursed Wave, our\0"
        "best course of action is to run a\0"
        "jamming program in the area where\0"
        "the Wave is believe to exist, and\0"
#else
        "infection is the #YCursed Wave#W, our\0"
        "best course of action is to run a\0"
        "jamming program to the area where\0"
        "the Wave is believed to exist, and\0"
#endif
        "stop the spread. We will need\0"
        "Helba's assistance for this.\0"
        "\0"
        "Head over to Net Slum. I've also\0"
        "found the Keywords that will take\0"
        "you directly to it:\0"
        "#B\x83\xa9 Pulsating Truth's Core#W.\0",
    },
    {
        65,
        0,
        0,
        "Plea%%9",
        "Au]$",
        19,
        5,
        "\0"
#if GAME >= 2
        "Fid@h=l6 is goi&g to *o (uts^d-\0"
#else
        "Fid@h=l6 is goi&g to *o (%ts^d-\0"
#endif
        "with m! f>~gm?nt.\0"
        "\0"
        "=lea%%9, %%ri4g ;t bac@!\0",
    },
    {
        66,
        0,
        0,
        "Orders",
        "Lios",
        22,
        3,
        "\0"
        "Investigating infected area.\0"
        "Details at #Y\x83\xb0 Town#W Weapon Shop.\0",
    },
    {
        67,
        0,
        0,
        "Perfect",
        "BlackRose",
        15,
        7,
        "\0"
        "Contact me when you're ready.\0"
        "Just leave everything to me. I'll\0"
        "wait for you at #Y\x83\xa9 Town's#W Chaos\0"
        "Gate. Oh, and look at the Board\0"
        "before you come.\0"
        "Later!\0",
    },
    {
        68,
        0,
        0,
        "No Subject",
        "Wiseman",
        9,
        17,
        "\0"
        "You were able to receive help from\0"
        "Lios and Helba. I am impressed.\0"
        "\0"
        "And Helba, Queen of the Dark, has\0"
#if GAME >= 2
        "finally raised her army.\0"
#else
        "  raised finally her army.\0"
#endif
        "Apeiron, King of Light, beckons...\0"
        "Against the abominable \"Wave,\"\0"
        "  together they fight.\0"
        "\0"
        "It's just like the Epitaph.\0"
        "\0"
        "We still do not know the origin of\0"
        "the \"Cursed Wave,\" but with help\0"
        "from Helba and Lios, we should be\0"
        "able to narrow it down.\0"
        "It's all because of you.\0",
    },
    {
        69,
        0,
        0,
        "Operation",
        "Wiseman",
        9,
        10,
        "\0"
        "Reflecting on the mistake we made,\0"
#if GAME >= 2
        "instead of running the jamming\0"
#else
        "instaed of running the jamming\0"
#endif
        "program on the area itself, we\0"
        "will now try to quarantine the\0"
        "area where we believe the #YWave#W\0"
        "exists. I believe it is the most\0"
        "effective method. I would like to\0"
        "talk about the plan in detail.\0"
        "Please come to the Net Slum.\0",
    },
    {
        70,
        0,
        0,
        "Operation 2",
        "Wiseman",
        9,
        27,
        "\0"
        "Reports from Lios and Helba:\0"
        "\0"
        "Lios:\0"
        ">There is a new victim. From the\0"
        ">active movements in our cover-up\0"
        ">unit, this information seems to\0"
        ">be true.\0"
        "\0"
        "Helba:\0"
        ">In #Y\x83\xb0 server#W, the data volume\0"
        ">of area #B\x83\xb0 Chatting Snaring Twins#W\0"
        ">is increasing. There are no other\0"
        ">significant increases, so we\0"
        ">should hit this area first.\0"
        "\0"
        "As you can read from the report,\0"
        "#B\x83\xb0 Chatting Snaring Twins#W seems\0"
        "to be it. I suggest we execute\0"
        "our plan.\0"
        "\0"
        "Operation: #YTETRAPOD#W\0"
        "\0"
        "Assemble at Net Slum.\0"
        "That is all.\0"
        "\0"
        "\0",
    },
    {
        71,
        0,
        0,
        "Cleared Game Data",
        "MIN@BANDAI",
        24,
        20,
        "\0"
        "Congratulations on clearing\0"
        ".hack//OUTBREAK. You now have the\0"
        "#YData Flag#W for .hack//OUTBREAK.\0"
        "\0"
        "Game data saved in this condition\0"
        "(in yellow) can be imported into\0"
        "the next volume. Data without the\0"
        "Data Flag will not be imported, so\0"
        "please be careful.\0"
        "\0"
        "You may continue with your\0"
        "adventure with the current data.\0"
        "(The main story will not proceed).\0"
        "\0"
        "Items and experience obtained\0"
        "after clearing can be imported to\0"
        "the next volume so you can\0"
        "strengthen your character before\0"
        "you continue with the story.\0",
    },
    {
        72,
        0,
        0,
        "Speak =@[&",
        "Au]$",
        19,
        3,
        "\0"
        "Plea$e com& to #Y\x83\xb0 t*wn#W.\0"
        "I must tel@ yo5 someth?ng.\0",
    },
    {
        73,
        0,
        0,
        "Virus Cores 3",
        "Helba",
        17,
        27,
        "\0"
        "Search for the required Virus Cores\0"
        "according to this information:\0"
        "\0"
        "#Y\x83\xa2#W server and #Y\x83\xa6#W server:\0"
        "\0"
        "Small-size Monsters: #YVirus Core A#W\0"
        "Mid-size Monsters: #YVirus Core B#W\0"
        "Large-size Monsters: #YVirus Core C#W\0"
        "(there are exceptions)\0"
        "\0"
        "#Y\x83\xa9#W server:\0"
        "\0"
        "Small-size Monsters: #YVirus Core D#W\0"
        "Mid-size Monsters: #YVirus Core E#W\0"
        "Large-size Monsters: #YVirus Core F#W\0"
        "(there are exceptions)\0"
        "\0"
        "#Y\x83\xb0#W server:\0"
        "\0"
        "Small-size Monsters: #YVirus Core G#W\0"
        "Mid-size Monsters: #YVirus Core H#W\0"
        "Large-size Monsters: #YVirus Core I#W\0"
        "(there are exceptions)\0"
        "\0"
        "\0"
        "#R\0",
    },
    {
        74,
        0,
        0,
        "Moving",
        "Lios",
        22,
        9,
        "\0"
        "The huge data believed to be the\0"
#if GAME >= 2
        "#YCursed Wave is still on the move#W.\0"
        "Our previous methods will\0"
#else
        "#YCursed Wave#Y is still on the move.\0"
        "Our methods in the past will\0"
#endif
        "probably fail. Come to #Y\x83\xb6 Town#W for\0"
        "a meeting. I have confirmed your\0"
        "registration for #Y\x83\xb6 server#W.\0"
        "\0"
        "Select it at the Chaos Gate.\0",
    },
    {
        75,
        0,
        0,
        "Just a Little More",
        "Au]$",
        19,
        7,
        "\0"
        "#0, thank &3u.\0"
        "I migh! have as=e~ you t8 d+\0"
        "s6methi>g very hor}ible...\0"
        "\0"
        "But please @end me your hel7 5\0"
        "lit$l2 4ore...\0",
    },
    {
        76,
        0,
        0,
        "Assemble",
        "Wiseman",
        9,
        4,
        "\0"
        "Operation preparations are\0"
        "complete. Assemble at #Y\x83\xb6 town#W as\0"
        "soon as you receive this e-mail.\0",
    },
    {
        77,
        0,
        0,
        "Board",
        "BlackRose",
        15,
        2,
        "\0"
        "Check out the Board.\0",
    },
    {
        78,
        0,
        0,
        "I >m sorry",
        "Au]$",
        19,
        11,
        "\0"
        "#0,\0"
        "I wanted you to $^44 Morganna, but\0"
        "@ecau=e o> it, Orca... 0 am so5ry.\0"
        "\0"
        "}o no fig?t with Cubia. &$bia is\0"
        "[o6rs and the Bracelet's ~<a2\"w.\0"
        "\0"
        "!o defeat =5bia is to 9{s8%%0y the\0"
        "Bracelet. Do not <+*3t with Cubia\0"
        "y1/.\0",
    },
    {
        79,
        0,
        0,
        "Harald",
        "Tartarga",
        26,
        18,
        "\0"
        "I don't remember when, but I talked\0"
        "with a wandering AI named Harald.\0"
        "After talking his share, he asked,\0"
        "\"Where is the Sanctuary?\" I didn't\0"
        "know what he was talking about, but\0"
        "he was persistent so I told him, \0"
        "\"You know about it the best.\" Then,\0"
        "he was content and left mumbling,\0"
        "\"That is true. I think it was in\0"
        "#B\x83\xa2 Reincarnated Purgatorial Altar#W.\"\0"
        "\0"
        "There might be something at:\0"
        "#B\x83\xa2 Reincarnated Purgatorial Altar#W.\0"
        "\0"
        "\0"
        "\0"
        "\0",
    },
    {
        80,
        0,
        0,
        "System Normalized",
        "CC Corporation",
        23,
        7,
        "\0"
#if GAME >= 2
        "Thank for your assistance in\0"
        "the normalization of \"The World's\"\0"
        "system. Please enjoy the true form\0"
        "of \"The World.\"\0"
#else
        "Thank you for your assistance in\0"
        "the normalization of #YThe World#W's\0"
        "system. Please enjoy the true form\0"
        "of #YThe World#W\0"
#endif
        "\0"
        "           Lios the pig-headed. :-)\0",
    },
    {
        81,
        0,
        0,
        "How Are You?",
        "Aura",
        20,
        5,
        "\0"
        "There is something I would like to\0"
        "give you. Please come with Orca to:\0"
        "#B\x83\xa2 Bursting Passed Over Aqua Field#W.\0"
        "\0",
    },
    {
        82,
        0,
        0,
        "Virus Cores 4",
        "Helba",
        17,
        33,
        "\0"
        "I will add new information about\0"
        "Virus Cores.\0"
        "\0"
        "#Y\x83\xa2#W server and #Y\x83\xa6#W server:\0"
        "\0"
        "Small-size Monsters: #YVirus Core A#W\0"
        "Mid-size Monsters: #YVirus Core B#W\0"
        "Large-size Monsters: #YVirus Core C#W\0"
        "(there are exceptions)\0"
        "\0"
        "#Y\x83\xa9#W server:\0"
        "\0"
        "Small-size Monsters: #YVirus Core D#W\0"
        "Mid-size Monsters: #YVirus Core E#W\0"
        "Large-size Monsters: #YVirus Core F#W\0"
        "(there are exceptions)\0"
        "\0"
        "#Y\x83\xb0#W server:\0"
        "\0"
        "Small-size Monsters: #YVirus Core G#W\0"
        "Mid-size Monsters: #YVirus Core H#W\0"
        "Large-size Monsters: #YVirus Core I#W\0"
        "(there are exceptions)\0"
        "\0"
        "#Y\x83\xb6#W server:\0"
        "\0"
        "Small-size Monsters: #YVirus Core J#W\0"
        "Mid-size Monsters: #YVirus Core K#W\0"
        "Large-size Monsters: #YVirus Core L#W\0"
        "(there are exceptions)\0"
        "\0"
        "#R\0",
    },
    {
        83,
        0,
        0,
        "No Subject",
        "Gardenia",
        13,
        3,
        "\0"
        "Going to:\0"
        "#B\x83\xa6 Beautiful Someone's Treasure Gem#W.\0",
    },
    {
        84,
        0,
        0,
        "Giant of Heavens",
        "ROY@BANDAI",
        24,
        19,
        "\0"
        "Have you seen the #YMystical Giant#W\0"
        "in the heavens of \x83\xa2 Areas?!\0"
        "\0"
        "According to rumors, the aerial\0"
        "fleet transporting the Giant\0"
        "thousands of years ago was in an\0"
        "accident and now wanders with\0"
        "the giant forever.\0"
        "\0"
        "#B\x83\xa2 Hideous Someone's Giant#W\0"
        "\0"
        "Use this Keyword to solve the\0"
        "mystery of the cursed fleet\0"
        "wandering in the heavens!\0"
        "\0"
        "PS: I forgot to tell you, but I\0"
        "added a #GVirus Core T#W in your\0"
        "items.\0",
    },
    {
        85,
        1,
        0,
        "What do you...",
        "BlackRose",
        15,
        6,
        "\0"
        "do what when you're in your room?\0"
        "Don't just play games, you should\0"
        "go out and work out.\0"
#if GAME >= 2
        "You'll get fat! =)\0"
#else
        "You'll get fat =)\0"
#endif
        "\0",
        ReMail[22],
        ReMail[23],
    },
    {
        86,
        1,
        0,
        "RE: Well sometimes...",
        "BlackRose",
        15,
        8,
        "\0"
        ">Aside from PE, I play soccer\0"
        ">with my friends...\0"
        ">\0"
        ">But only once in a while though.\0"
        "\0"
        "I don't play soccer, but I like\0"
        "watching it.\0",
        ReMail[24],
        ReMail[25],
    },
    {
        87,
        1,
        0,
        "RE: How about you?",
        "BlackRose",
        15,
        9,
        "\0"
        "Thanks for asking!\0"
        "I'm on my school's varsity tennis\0"
        "team! I'm the only one on varsity\0"
        "as a sophomore!\0"
        "\0"
        "My goal is to play center court in\0"
        "Wimbledon! Heh heh. :)\0"
        "\0",
        ReMail[26],
        ReMail[27],
    },
    {
        88,
        1,
        0,
        "RE: Sophomore...?!",
        "BlackRose",
        15,
        6,
        "\0"
        ">A sophomore in high school?\0"
        "\0"
        "Yeah, I'm a sophomore.\0"
        "Didn't I tell you?\0"
        "\0",
        ReMail[28],
        ReMail[29],
    },
    {
        89,
        0,
        0,
        "RE: I'm in 8th grade",
        "BlackRose",
        15,
        8,
        "\0"
        ">...did you know?\0"
        "\0"
        "Oh, you're in 8th grade...I see...\0"
        "Well if you have any problems,\0"
        "come talk to big sister.\0"
        "...yeah right, heh heh ;)\0"
        "\0",
    },
    {
        90,
        1,
        0,
        "In the beginning",
        "BlackRose",
        15,
        3,
        "\0"
        "You were kind of hopeless in the\0"
        "beginning, but you're not that bad.\0",
        ReMail[30],
        ReMail[31],
    },
    {
        91,
        0,
        0,
        "Stuff...",
        "BlackRose",
        15,
        4,
        "\0"
        "Things are all happening at once,\0"
        "I'm counting on you, partner!\0"
        "\0",
    },
    {
        92,
        1,
        0,
        "It's Mistral ;)",
        "Mistral",
        16,
        7,
        "\0"
        "I baked an apple pie the other\0"
        "day, but I kind of messed up ;(\0"
        "I burned the apple filling on\0"
        "it a bit...\0"
        "\0"
        "What do you like #0?\0",
        ReMail[32],
        ReMail[33],
    },
    {
        93,
        1,
        0,
        "RE: Apple Pie",
        "Mistral",
        16,
        10,
        "\0"
        ">I love apple pie! Vanilla ice\0"
#if GAME >= 2
        ">cream on a hot apple pie is the\0"
#else
        ">cream on a hot applepie is the\0"
#endif
        ">best!\0"
        "\0"
        "yup yup ;)\0"
        "It's sooooo good.\0"
        "\0"
        "But I'm better at making dinner\0"
        "than dessert.\0",
        ReMail[34],
        ReMail[35],
    },
    {
        94,
        1,
        0,
        "RE: Beef Stew",
        "Mistral",
        16,
        12,
        "\0"
        ">Beef stew is my favorite!\0"
        "\0"
        "#0, you like beef stew?\0"
        "I'm really good at making beef\0"
        "stew! \0"
        "\0"
        "In our house we add butter in the\0"
        "end. Then even if you use cheap\0"
#if GAME >= 2
        "beef, it's still really good! :9\0"
#else
        "beef, it's still really good :9\0"
#endif
        "\0"
        "\0",
        ReMail[36],
        ReMail[37],
    },
    {
        95,
        1,
        0,
        "RE: You're good cook",
        "Mistral",
        16,
        9,
        "\0"
        ">Thanks.\0"
        ">I'll try it next time.\0"
        "\0"
#if GAME >= 2
        "But I mess up a lot too! :l\0"
#else
        "But I mess up a lot too :|\0"
#endif
        "#0, do you buy\0"
        "groceries?\0"
        "\0"
        "\0",
        ReMail[38],
        ReMail[39],
    },
    {
        96,
        0,
        0,
        "RE: Sometimes...",
        "Mistral",
        16,
        13,
        "\0"
        ">I get dragged to carry stuff. :-)\0"
        ">I was so surprised to find out\0"
        ">things I eat are so expensive.\0"
        "\0"
        "Heh, heh, I've never bought\0"
        "anything at the regular price.\0"
        "If you go when they're about to\0"
        "close, the fresh expensive foods\0"
        "are more than half off!!! And I\0"
        "love to haggle it even lower. :)\0"
        "\0"
        "\0",
    },
    {
        97,
        0,
        0,
        "Do you",
        "Mistral",
        16,
        5,
        "\0"
        "Do you cook?\0"
        "Guys these days need to be able\0"
        "to cook if you want to be popular\0"
        "with the girls. :D\0",
    },
    {
        98,
        1,
        0,
        "Question",
        "Piros",
        8,
        7,
        "\0"
        "I'll never forget what it's like to\0"
        "be young, but I have a dilemma\0"
        "because I have a heart of a boy!\0"
        "My youth was dedicated to graphics!\0"
        "What does youth mean to you?\0"
        "\0",
        ReMail[40],
        ReMail[41],
    },
    {
        99,
        1,
        0,
        "Ideas About Youth",
        "Piros",
        8,
        8,
        "\0"
        "Ha ha, that might be true!\0"
        "You're right, fair eyes!\0"
        "You're indeed someone I can trust!\0"
        "And I'm great for trusting you!!\0"
        "By the way, fair eyes, are games\0"
        "something we don't need?\0"
        "\0",
        ReMail[42],
        ReMail[43],
    },
    {
        100,
        1,
        0,
        "RE: Good to Have",
        "Piros",
        8,
        16,
        "\0"
        ">I think they're good to have.\0"
        ">Don't know about playing them all\0"
        ">the time, but it lets you \0"
        ">experience things you normally\0"
        ">can't.\0"
        "\0"
        "You are indeed right! Games are\0"
        "fun, but don't use terms like\0"
        "crap!\0"
        "\0"
        "There's even a saying, you don't\0"
        "need a knife to kill off a game\0"
        "maker. Just call it crap.\0"
        "\0"
        "\0",
        ReMail[44],
        ReMail[45],
    },
    {
        101,
        0,
        0,
        "RE: Are you",
        "Piros",
        8,
        8,
        "\0"
        ">someone that makes games?\0"
        "\0"
        "I won't answer any questions\0"
        "about my personal life! It's\0"
        "much cooler if it's a mystery.\0"
        "Ha ha ha ha ha.\0"
        "\0",
    },
    {
        102,
        0,
        0,
        "Bit Worried",
        "Piros",
        8,
        5,
        "\0"
        "You have not seem well these days.\0"
        "You should put plum dressing on\0"
        "a baked banana and eat it!\0"
        "\0",
    },
    {
        103,
        1,
        0,
        "Yojimbo",
        "Sanjuro",
        4,
        6,
        "\0"
        "My name is from the character\0"
        "\"Kuwabatake Sanjuro\" in the\0"
        "film classic \"Yojimbo.\"\0"
        "\0"
        "\0",
        ReMail[46],
        ReMail[47],
    },
    {
        104,
        1,
        0,
        "RE: Really?",
        "Sanjuro",
        4,
        11,
        "\0"
        ">I see.\0"
        ">I thought it was an archaic name,\0"
        ">but it was from a character in a\0"
        ">movie. It's a pretty cool name.\0"
        "\0"
        "I love Mifune.\0"
        "I even have his figure.\0"
        "\0"
        "\0"
        "\0",
        ReMail[48],
        ReMail[49],
    },
    {
        105,
        1,
        0,
        "RE: Wow",
        "Sanjuro",
        4,
        10,
        "\0"
        ">What is it like?\0"
        "\0"
        "It has a pretty good sword, but I\0"
#if GAME >= 2
        "wish it had that vase-like thing\0"
#else
        "wish it had that vase like thing\0"
#endif
        "that had the sake in it as well...\0"
        "\0"
        "Then it would be great...\0"
        "\0"
        "\0",
        ReMail[50],
        ReMail[51],
    },
    {
        106,
        0,
        0,
        "RE: That's",
        "Sanjuro",
        4,
        12,
        "\0"
        ">It's not a vase, they call it\0"
        ">\"tokkuri.\"\0"
        "\0"
        "I see! It's called a \"tokkuri.\"\0"
        "\0"
        "I learned something new today.\0"
        "\0"
        "Japanese is very difficult.\0"
        "\0"
        "\0"
        "\0",
    },
#if GAME >= 2
    {
        107,
        0,
        0,
        "Yojimbo 2",
        "Sanjuro",
        4,
        4,
        "\0"
        "If you need me call me anytime.\0"
        "Depending on the circumstance,\0"
        "I'll help you out.\0",
    },
#else
    {
        107,
        0,
        0,
        "Yojimbo",
        "Sanjuro",
        4,
        4,
        "\0"
        "If you need me call me anytime.\0"
        "Depending on the circumstance,\0"
        "I'll help you out.\0",
    },
#endif
    {
        108,
        1,
        0,
        "Things I Like",
        "Gardenia",
        13,
        2,
        "\0"
        "I like raw food...\0",
        ReMail[52],
        ReMail[53],
    },
    {
        109,
        1,
        0,
        "RE: Really?",
        "Gardenia",
        13,
        5,
        "\0"
        ">Like what?\0"
        "\0"
        "Octopus.\0"
        "\0",
        ReMail[54],
        ReMail[55],
    },
    {
        110,
        1,
        0,
        "RE: I like them too",
        "Gardenia",
        13,
        7,
        "\0"
        ">Octopi are kinda funny, you can't\0"
        ">blame them for anything.\0"
        "\0"
        "Hm?\0"
        "What are you talking about?\0"
        "\0",
        ReMail[56],
        ReMail[57],
    },
    {
        111,
        0,
        0,
        "RE: Huh?",
        "Gardenia",
        13,
        11,
        "\0"
        ">What do you like about octopi?\0"
        "\0"
        "The texture.\0"
        "I prefer octopi, squids, and sea\0"
        "cucumbers. Anything with a chewy\0"
        "texture.\0"
        "\0"
        "I especially love the suction\0"
        "cups.\0"
        "\0",
    },
    {
        112,
        0,
        0,
        "Hmmm",
        "Gardenia",
        13,
        4,
        "\0"
        "I think we'll get along very well.\0"
        "\0"
        "\0",
    },
    {
        113,
        1,
        0,
        "BIO",
        "Natsume",
        11,
        8,
        "\0"
        "Real Name: Natsume Oguro, \0"
        "9th grade, 15 years old. I'm a\0"
        "librarian at the school. I started\0"
        "the game to change myself. I'll\0"
        "probably cause lots of trouble,\0"
        "but thanks for having me on\0"
        "your team.\0",
        ReMail[58],
        ReMail[59],
    },
    {
        114,
        1,
        0,
        "RE: I'm 8th grade",
        "Natsume",
        11,
        15,
        "\0"
        ">You're one year older than me.\0"
        ">I only started playing recently\0"
        ">too.\0"
        ">\0"
        ">It's been fun!\0"
        "\0"
        "You're a year younger than me?\0"
        "You seemed reliable, so I thought\0"
        "you were older. You're much\0"
        "better than I am =)\0"
        "\0"
        "Do you read books?\0"
        "\0"
        "\0",
        ReMail[60],
        ReMail[61],
    },
    {
        115,
        1,
        0,
        "RE: I read",
        "Natsume",
        11,
        12,
        "\0"
        ">I like science fiction. But\0"
        ">books are so expensive, I\0"
        ">don't have enough money...\0"
        "\0"
        "Wow, I love them too! I'm a\0"
        "librarian because then I can\0"
        "read the new titles before\0"
        "anyone else =)\0"
        "\0"
        "And if I like it, I'll go buy\0"
        "it at the book store.\0",
        ReMail[62],
        ReMail[63],
    },
    {
        116,
        0,
        0,
        "RE: Favorite books",
        "Natsume",
        11,
        10,
        "\0"
        ">Don't you sometimes feel like\0"
        ">reading your favorite book again?\0"
        "\0"
        "Yes, after you read it several\0"
        "times, it feels different. My\0"
        "dream is to fill my bookshelf\0"
        "with my favorite books.\0"
        "\0"
        "\0",
    },
    {
        117,
        0,
        0,
        "=)",
        "Natsume",
        11,
        6,
        "\0"
        "I'm so happy I can play with\0"
        "you, #0! I feel like\0"
        "I can change. Please call me\0"
        "up from now on as well  :)\0"
        "\0",
    },
    {
        118,
        0,
        0,
        "Revenge!",
        "Piros",
        8,
        6,
        "\0"
        "I found out the location of the cat\0"
        "player that humiliated me! Come to:\0"
        "#B\x83\xa9 Shapeless Haunted Holy Ground#W\0"
        "to bear witness!\0"
        "\0",
    },
    {
        119,
        0,
        0,
        "No Subject",
        "Gardenia",
        13,
        3,
        "\0"
        "#B\x83\xa9 Quiet Oblivious Cabbage#W.\0"
        "\0",
    },
    {
        120,
        0,
        0,
        "Help Needed",
        "Sanjuro",
        4,
        6,
        "\0"
        "Rumors of a great sword in:\0"
        "#B\x83\xa9 Bitter Hot-Blooded Sand Trap#W.\0"
        "If you have time come with me to\0"
        "the lowest level.\0"
        "\0",
    },
    {
        121,
        0,
        0,
        "I'll be stronger!",
        "Natsume",
        11,
        6,
        "\0"
        "Hello! It's good-bye to the\0"
        "useless old Natsume! The next\0"
        "time we meet, my level will\0"
        "be #Y10 times#W more!!\0"
        "Until then!\0",
    },
    {
        122,
        0,
        0,
        "Don't have to",
        "Moonstone",
        7,
        3,
        "\0"
        "But assist.\0"
        "#B\x83\xa9 Bottomless Guffawing Raw Ore#W.\0",
    },
    {
        123,
        0,
        0,
        "Reversed City",
        "RIKA@BANDAI",
        24,
        10,
        "\0"
        "The reversed city in the sky.\0"
#if GAME >= 2
        "No one knows its true name, or\0"
        "what happened to its residents.\0"
        "\0"
        "For the secrets, head to:\0"
        "#B\x83\xa6 Bitter Fantasy Mirror World#W\0"
        "and see with your own eyes!\0"
        "\0"
#else
        "None knows its true name. Or\0"
        "what had happened to its\0"
        "residents...\0"
        "\0"
        "For the secrets, head to:\0"
        "#B\x83\xa6 Bitter Fantasy Mirror World#W\0"
        "and see with your own eyes!\0"
#endif
        "\0",
    },
    {
        124,
        1,
        0,
        "Yesterday",
        "BlackRose",
        15,
        5,
        "\0"
        "We had swimming in PE, and I was\0"
        "amazed how many people couldn't\0"
        "swim...\0"
        "\0",
        ReMail[64],
        ReMail[65],
    },
    {
        125,
        1,
        0,
        "RE: I heard",
        "BlackRose",
        15,
        7,
        "\0"
        ">There are schools without swimming\0"
        ">classes.\0"
        "\0"
        "I guess it's the problem with the\0"
        "amount of space available. OK, now\0"
#if GAME >= 2
        "I feel like swimming.\0",
#else
        "I feel like swimming\0",
#endif
        ReMail[66],
        ReMail[67],
    },
    {
        126,
        1,
        0,
        "RE: Swim?",
        "BlackRose",
        15,
        8,
        "\0"
        "Of course! We used to live in\0"
        "Malibu until I was in the 6th\0"
        "grade, and we used to go\0"
        "swimming every day in the\0"
        "summer! Though, I went for the\0"
        "hotdog stands. :9~\0"
        "\0",
        ReMail[68],
        ReMail[69],
    },
    {
        127,
        1,
        0,
        "RE: Everyday...",
        "BlackRose",
        15,
        10,
        "\0"
        ">Then you can swim like a dophin?\0"
        "\0"
        "I'm the best swimmer out of the\0"
        "girls in my class. I'm known as a\0"
        "mermaid. :)\0"
        "\0"
        "\0"
        "\0"
        "\0",
        ReMail[70],
        ReMail[71],
    },
    {
        128,
        0,
        0,
        "RE: Resistance",
        "BlackRose",
        15,
        10,
        "\0"
        ">Since you have no resistance? ;-)\0"
        "\0"
        "Hey! What do you mean by that!\0"
        "I have... I mean... what're you\0"
        "trying to imply! ;)\0"
        "\0"
        "\0"
        "\0"
        "\0",
    },
    {
        129,
        0,
        0,
        "Recently",
        "BlackRose",
        15,
        7,
        "\0"
        "You haven't called me! You need to\0"
#if GAME >= 2
        "call me every time you're in The\0"
#else
        "call me everytime you're in The\0"
#endif
        "World. I'm logged in just in case\0"
        "you call me!\0"
        "\0"
        "\0",
    },
#if GAME >= 2
    {
        130,
        1,
        0,
        "Chocolate",
        "Mistral",
        16,
        7,
        "\0"
        "Do you like chocolate?\0"
        "I love it. ;9~~\0"
        "\0"
        "I can eat an entire bar just by\0"
        "myself, so I think I'm getting\0"
        "fat these days. :(\0",
        ReMail[72],
        ReMail[73],
    },
#else
    {
        130,
        1,
        0,
        "Choclate",
        "Mistral",
        16,
        7,
        "\0"
        "Do you like chocolate?\0"
        "I love it. ;9~~\0"
        "\0"
        "I can eat an entire bar just by\0"
        "myself, so I think I'm getting\0"
        "fat these days. :(\0",
        ReMail[72],
        ReMail[73],
    },
#endif
    {
        131,
        1,
        0,
        "RE: I hate it!",
        "Mistral",
        16,
        6,
        "\0"
        ">I don't like chocolate!\0"
        "\0"
        "Then do you like jelly beans?\0"
        "\0"
        "\0",
        ReMail[74],
        ReMail[75],
    },
    {
        132,
        1,
        0,
        "RE: Yeah",
        "Mistral",
        16,
        9,
        "\0"
        "Then how about chocolate jelly\0"
        "beans? :)\0"
        "\0"
        "It's not like espresso beans where\0"
        "they just coat it, so you get the\0"
        "chewiness of the jelly bean with\0"
        "the chocolate flavor. :9~~\0"
        "\0",
        ReMail[76],
        ReMail[77],
    },
    {
        133,
        1,
        0,
        "RE: Really?",
        "Mistral",
        16,
        9,
        "\0"
        ">Can you get that at a convenience\0"
        ">store?\0"
        "\0"
        "Yeah, you can. In the fall, I think\0"
        "they'll have white chocolate jelly\0"
        "beans as part of their new flavor!\0"
        ";9\0"
        "\0",
        ReMail[78],
        ReMail[79],
    },
    {
        134,
        0,
        0,
        "RE: New Flavors",
        "Mistral",
        16,
        15,
        "\0"
        ">New flavors come out in the fall?\0"
        "\0"
        "Yeah. :D\0"
        "\0"
        "I'm just going to buy like whole\0"
        "boxes of them and then I'll get\0"
        "fat. :(\0"
        "\0"
#if GAME >= 2
        "But, see, if you say you'll buy it\0"
#else
        "But, see if you say you'll buy it\0"
#endif
        "next time, they've usually\0"
        "stopped production on them...\0"
        "I'm still not over the fact that\0"
        "I couldn't buy urchin jelly\0"
        "beans... *sniff*\0",
    },
    {
        135,
        0,
        0,
        "You in Love?",
        "Mistral",
        16,
        6,
        "\0"
        "Hey kid! You're probably busy\0"
        "playing and studying, but don't\0"
        "forget to fall in love as well!\0"
        "\0"
        "... love... so long ago...*sigh*\0",
    },
    {
        136,
        1,
        0,
        "Question 2",
        "Piros",
        8,
        7,
        "\0"
        "Chinese food and hot pots are my\0"
        "secret love, but I feel that is a\0"
        "little different from love these\0"
        "days.\0"
        "\0"
        "What is love to you?\0",
        ReMail[80],
        ReMail[81],
    },
    {
        137,
        1,
        0,
        "Answer to Love",
        "Piros",
        8,
        8,
        "\0"
        "Wooooooooah! Amazing! He of fair\0"
        "eyes! You're amazing that you\0"
        "answered, but I'm amazed at me\0"
        "for questioning you! So he of\0"
        "fair eyes, do you prefer yakitori\0"
        "with sauce or without sauce?\0"
        "\0",
        ReMail[82],
        ReMail[83],
    },
    {
        138,
        1,
        0,
        "Answer to Yakitori",
        "Piros",
        8,
        6,
        "\0"
        "I see, that is true. I apologize.\0"
        "\0"
        "Then how about ramen? Do you\0"
        "prefer miso or soy sauce?\0"
        "\0",
        ReMail[84],
        ReMail[85],
    },
    {
        139,
        0,
        0,
        "Answer to Ramen",
        "Piros",
        8,
        5,
        "\0"
        "Hmmm...\0"
        "You are different from me.\0"
        "I like pork flavored.\0"
        "\0",
    },
    {
        140,
        0,
        0,
        "Team",
        "Piros",
        8,
        5,
        "\0"
        "I think our team play has improved\0"
        "a great deal! I believe we are now\0"
        "brothers!\0"
        "\0",
    },
    {
        141,
        1,
        0,
        "Hidden Fortress",
        "Sanjuro",
        4,
        5,
        "\0"
        "Mr. Mifune is also in a movie\0"
        "titled, \"Hidden Fortress.\"\0"
        "This is another great film.\0"
        "\0",
        ReMail[86],
        ReMail[87],
    },
    {
        142,
        1,
        0,
        "Hidden Fortress 2",
        "Sanjuro",
        4,
        5,
        "\0"
        "This is a famous story, but the\0"
        "characters from Star Wars were\0"
        "based on \"Hidden Fortress.\"\0"
        "\0",
        ReMail[88],
        ReMail[89],
    },
    {
        143,
        1,
        0,
        "RE: !!",
        "Sanjuro",
        4,
        10,
        "\0"
        ">Wow! \"Hidden Fortress\" is pretty\0"
        ">cool!!\0"
        "\0"
#if GAME >= 2
        "But it is not great because of this.\0"
#else
        "But it is not great because of it.\0"
#endif
        "I suggest you watch it yourself,\0"
        "instead of me trying to explain it\0"
        "to you.\0"
        "\0"
        "\0",
        ReMail[90],
        ReMail[91],
    },
    {
        144,
        0,
        0,
        "RE: I'll watch it!",
        "Sanjuro",
        4,
        10,
        "\0"
        ">After hearing you talk about it,\0"
        ">I really want to watch it. I'll\0"
        ">watch it soon.\0"
        "\0"
        "There are plot twists after plot\0"
        "twists. It is unpredictable and\0"
        "very interesting.\0"
        "\0"
        "\0",
    },
    {
        145,
        0,
        0,
        "Sorry",
        "Sanjuro",
        4,
        5,
        "\0"
        "It seems you're helping me out\0"
        "more these days, and I thought\0"
        "I was lending you a hand.\0"
        "\0",
    },
    {
        146,
        1,
        0,
        "Movies",
        "Gardenia",
        13,
        3,
        "\0"
        "I like watching movies.\0"
        "\0",
        ReMail[92],
        ReMail[93],
    },
    {
        147,
        1,
        0,
        "RE: Foreign Films",
        "Gardenia",
        13,
        6,
        "\0"
        ">What kind?\0"
        "\0"
        "\0"
        "Mostly foreign films.\0"
        "\0",
        ReMail[94],
        ReMail[95],
    },
    {
        148,
        1,
        0,
        "RE: Recent ones?",
        "Gardenia",
        13,
        7,
        "\0"
        ">Do you watch recent ones or\0"
        ">old ones?\0"
        "\0"
        "\0"
        "The one I saw last weekend was\0"
        "good.\0",
        ReMail[96],
        ReMail[97],
    },
    {
        149,
        0,
        0,
        "RE: What was it?",
        "Gardenia",
        13,
        10,
        "\0"
        ">Which one was it? If it was good\0"
        ">may be I'll go watch it.\0"
        "\0"
        "\0"
        "A very good Hong Kong movie, but\0"
        "the gun action sequence was too\0"
        "bland. Wire sequences were done\0"
        "very well though.\0"
        "\0",
    },
    {
        150,
        0,
        0,
        "Hmm...uh",
        "Gardenia",
        13,
        5,
        "\0"
        "You are sometimes out of it, but\0"
        "you seem to be a good person.\0"
        "I do not dislike you.\0"
        "\0",
    },
    {
        151,
        1,
        0,
        "Lord of the Rings",
        "Natsume",
        11,
        4,
        "\0"
        "Do you know \"Lord of the Rings?\"\0"
        "It's a sequel to \"The Hobbit.\"\0"
        "\0",
        ReMail[98],
        ReMail[99],
    },
    {
        152,
        1,
        0,
        "RE: What is it about?",
        "Natsume",
        11,
        10,
        "\0"
        ">Is it interesting?\0"
        "\0"
        "\0"
        "Um...I don't want to spoil the\0"
        "story, but it's a fantasy novel.\0"
        "\0"
        "I just really love it.\0"
        "\0"
        "\0",
        ReMail[100],
        ReMail[101],
    },
    {
        153,
        1,
        0,
        "RE: Fantasy Novels",
        "Natsume",
        11,
        15,
        "\0"
        ">Can you tell me a little more\0"
        ">about Lord of the Rings?\0"
        ">But no spoilers! :-)\0"
        "\0"
        "\0"
        "It's a trilogy out in paperback.\0"
        "It's very intersting and deep.\0"
        "Each book is just filled with \0"
        "story. You just get sucked into\0"
        "its world.\0"
        "I won't go into the details about\0"
        "it, though. :)\0"
        "\0"
        "\0",
        ReMail[102],
        ReMail[103],
    },
    {
        154,
        0,
        0,
        "RE: Three Books!",
        "Natsume",
        11,
        14,
        "\0"
        ">That seems like a pain to read...\0"
        ">But I kinda wanna read it now...\0"
        "\0"
        "\0"
        "There's a lot to understand in the\0"
        "first book, so a lot of people\0"
        "stop there, but after the first\0"
        "third of book 2, it gets very\0"
        "interesting.\0"
        "\0"
        "I highly recommend it!\0"
        "\0"
        "\0",
    },
    {
        155,
        0,
        0,
        "A Question",
        "Natsume",
        11,
        6,
        "\0"
        "Am I useful? I feel like I'm just\0"
        "in the way of things...\0"
        "\0"
        "I'm going to try a lot harder, so\0"
        "please call me again.\0",
    },
    {
        156,
        1,
        0,
        "Hobbies...",
        "Moonstone",
        7,
        2,
        "\0"
        "...\0",
        ReMail[104],
        ReMail[105],
    },
    {
        157,
        1,
        0,
        "RE: My hobbies?",
        "Moonstone",
        7,
        10,
        "\0"
        ">I guess my hobbies are to build\0"
        ">models.\0"
        "\0"
        "\0"
        "Morning:\0"
        "Level up in The World for 2 hours.\0"
        "Jog around for 30 minutes.\0"
        "Shower.\0"
        "Breakfast.\0",
        ReMail[106],
        ReMail[107],
    },
    {
        158,
        1,
        0,
        "RE: Jogging",
        "Moonstone",
        7,
        11,
        "\0"
        ">You like to jog.\0"
        "\0"
        "Noon\0"
        "Lunch Break:\0"
        "50 push-ups\0"
        "50 sit-ups\0"
        "50 back strech\0"
        "50 squats\0"
        "Protein Drink\0"
        "\0",
        ReMail[108],
        ReMail[109],
    },
    {
        159,
        0,
        0,
        "RE: Wow",
        "Moonstone",
        7,
        12,
        "\0"
        ">You train that much every day?\0"
        "\0"
        "Night\0"
        "1000 jump-rope.\0"
        "Dinner, mainly tofu.\0"
        "50 10 kg bench press.\0"
        "50 squats.\0"
        "Shower.\0"
        "Sleep.\0"
        "\0"
        "\0",
    },
    {
        160,
        0,
        0,
        "No Subject",
        "Moonstone",
        7,
        3,
        "\0"
        "Glad to work with you.\0"
        "\0",
    },
    {
        161,
        1,
        0,
        "Introduction",
        "Marlo",
        3,
        7,
        "\0"
        "Introductions. Yeah, whatever.\0"
        "We're only going to see each other\0"
        "on the net, but I'm just writing\0"
        "to say hello.\0"
        "\0"
        "\0",
        ReMail[110],
        ReMail[111],
    },
    {
        162,
        1,
        0,
        "RE: Me Too",
        "Marlo",
        3,
        9,
        "\0"
        ">Nice to know you!\0"
        "\0"
        "That's a typical reply.\0"
        "But people don't usually\0"
        "reply to an e-mail like\0"
        "that. I'm sure we'll be\0"
        "fine.\0"
        "\0",
        ReMail[112],
        ReMail[113],
    },
    {
        163,
        1,
        0,
        "RE: Marlo's Character",
        "Marlo",
        3,
        10,
        "\0"
        ">You're character is so cool.\0"
        ">Kinda like a dark, brooding hero.\0"
        ">I like it.\0"
        "\0"
        "You do? It's weird, but thanks.\0"
        "I like it too.\0"
        "\0"
        "\0"
        "\0",
        ReMail[114],
        ReMail[115],
    },
    {
        164,
        0,
        0,
        "RE: Actually",
        "Marlo",
        3,
        11,
        "\0"
        ">When I first saw you, I thought\0"
        ">you were the enemy ;-)\0"
        "\0"
        "Yeah, people keep thinking that\0"
        "I'm a monster and attack me...\0"
        "Not that I don't blame them...\0"
        "\0"
        "But I don't want to be attacked\0"
        "by you, kid.\0"
        "\0",
    },
    {
        165,
        0,
        0,
        "Hey",
        "Marlo",
        3,
        7,
        "\0"
        "Buy me a drink sometime for all\0"
        "that time you drag me around.\0"
        "\0"
        "Just kidding. I hate other\0"
        "people buying me drinks.\0"
        "\0",
    },
    {
        166,
        1,
        0,
        "Wassup!",
        "Rachel",
        12,
        7,
        "\0"
        "Rachel: 19 years old.\0"
        "Working part-time everyday.\0"
        "Basically a free lancer.\0"
        "My dream is to become an\0"
        "Editor in Chief!\0"
        "Well, nice knowing ya.\0",
        ReMail[116],
        ReMail[117],
    },
    {
        167,
        1,
        0,
        "RE: Editor of?",
        "Rachel",
        12,
        18,
        "\0"
        ">Yeah, nice to know you.\0"
        ">So what kind of magazine do\0"
        ">you want to be the Editor of?\0"
        ">Comics? Literary? Fashion?\0"
        ">Gossip? Weekly News?\0"
        "\0"
        "Oh, I don't care, as long as I\0"
        "am \"Editor in Chief.\" But I\0"
        "wonder what I'd actually do\0"
        "though. Oh well, I guess I'll\0"
        "find out when I become one ;)\0"
        "\0"
        "\0"
        "\0"
        "\0"
        "\0"
        "\0",
        ReMail[118],
        ReMail[119],
    },
    {
        168,
        1,
        0,
        "RE: Why",
        "Rachel",
        12,
        14,
        "\0"
        ">Why do you want to become Editor\0"
        ">in Chief?\0"
        "\0"
        "Hm, I wonder? I guess I just like\0"
        "the \"Chief\" at the end of it, \0"
        "you know, like \"Commander in\0"
        "Chief.\" I hate being used, but I\0"
        "like to order people. I lost the\0"
        "Student Council election though.\0"
        "The impressions that I did on the\0"
        "stand was a hit...\0"
        "\0"
        "\0",
        ReMail[120],
        ReMail[121],
    },
    {
        169,
        0,
        0,
        "RE: Too bad",
        "Rachel",
        12,
        11,
        "\0"
        ">If you were the President, it\0"
        ">would've been fun.\0"
        "\0"
        "Yeah. Oh well, there's nothing you\0"
        "can do now. You gotta just keep\0"
        "on going.\0"
        "\0"
        "Let's just be optimistic.\0"
        "\0"
        "\0",
    },
    {
        170,
        0,
        0,
        "No Subject",
        "Rachel",
        12,
        5,
        "\0"
        "You are my business partner!\0"
        "Let's make big bucks!!\0"
        "\0"
        "\0",
    },
    {
        171,
        1,
        0,
        "About Me",
        "Nuke Usagimaru",
        5,
        4,
        "\0"
        "Real Name: Nuke Usagimaru\0"
        "I want to be a stand-up comic.\0"
        "\0",
        ReMail[122],
        ReMail[123],
    },
    {
        172,
        1,
        0,
        "RE: Hey",
        "Nuke Usagimaru",
        5,
        7,
        "\0"
        ">Yeah right...\0"
        "\0"
        "Hobby: Outdoors\0"
        "Creating a cardboard villa at\0"
        "Shinjuku Station.\0"
        "\0",
        ReMail[124],
        ReMail[125],
    },
    {
        173,
        1,
        0,
        "RE: ...hey",
        "Nuke Usagimaru",
        5,
        7,
        "\0"
        ">That's private property...\0"
        ">and it's indoors...\0"
        "\0"
        "Good catch.\0"
        "\0"
        "\0",
        ReMail[126],
        ReMail[127],
    },
    {
        174,
        0,
        0,
        "RE: Huh?",
        "Nuke Usagimaru",
        5,
        7,
        "\0"
        ">That was good?\0"
        "\0"
        "Right on dude!\0"
        "My friend's the same as me, so\0"
        "it doesn't go anywhere...\0"
        "\0",
    },
    {
        175,
        0,
        0,
        "Having Fun?",
        "Nuke Usagimaru",
        5,
        5,
        "\0"
        "So? Isn't an adventure with me\0"
        "just filled with thrills and gags?\0"
        "\0"
        "\0",
    },
    {
        176,
        0,
        0,
        "Yo!",
        "Nuke Usagimaru",
        5,
        19,
        "\0"
        "Wassup? I'm bad. It's kinda\0"
        "like I'm losing interest and\0"
        "stuff like that. Basically\0"
        "kinda feeling ugh...\0"
        "\0"
        "So, I want you to help me!\0"
        "I think if I fight a strong\0"
        "monster I'll feel refreshed,\0"
        "and might find out the reason\0"
        "why I've been down.\0"
        "\0"
        "So how about:\0"
        "#B\x83\xb0" "Attracting Fated Ebb and Flow#W?\0"
        "\0"
        "Isn't it the perfect Keyword for\0"
        "me? Come with me to the bottom\0"
        "of this dungeon! Thanks dude!\0"
        "\0",
    },
    {
        177,
        0,
        0,
        "Necrotic Eye",
        "Marlo",
        3,
        5,
        "\0"
        "Looking for a monster named\0"
        "#YNecrotic Eye#W. If you know\0"
        "where it is, take me there.\0",
    },
    {
        178,
        0,
        0,
        "Jobs",
        "Rachel",
        12,
        15,
        "\0"
        "Hey, how ya doin? Trying to mediate\0"
        "a trade takes too much effort, and\0"
#if GAME >= 2
        "the times call for a courier service.\0"
        "So, I started an item courier business\0"
        "and I gotta deliver to : #B\x83\xb0 Expansive#W\0"
        "#BCorrupted Ridgeline#W, but the monster\0"
        "there is strong, so I want you to help\0"
        "me.\0"
        "\0"
        "You'll help me, right?\0"
        "Yeah, I knew you would!\0"
        "\0"
        "Well, I'm logged in, so call me.\0"
        "\0",
#else
        "and the wid of times call for a\0"
        "delivery service. So, I started an\0"
        "item delivery business and I gotta\0"
        "deliver to :#B\x83\xb0 Expansive Corrupted#W\0"
        "#BRidgeline#W, but the monster there\0"
        "is strong, so I want you to help\0"
        "me.\0"
        "\0"
        "You'll help me, right?\0"
        "Yeah, I knew you would!\0"
        "\0"
        "Well, I'm logged in, so call me.\0",
#endif
    },
    {
        179,
        0,
        0,
        "No Subject",
        "Gardenia",
        13,
        2,
        "\0"
        "#B\x83\xb0 Dolorous Promised Clavicle#W.\0",
    },
    {
        180,
        0,
        0,
        "I give up",
        "Sanjuro",
        4,
        21,
        "\0"
        "To #0,\0"
        "I got an e-mail from CC Corp.\0"
        "\0"
#if GAME >= 2
        ">This is a special event for all\0"
        ">Samurai players:\0"
        ">\"Master Sword Quiz Dungeon\"!\0"
        ">Only those who answer and follow\0"
        ">the path correctly will recieve\0"
        ">the treasure: #GTonosama Sword#W!\0"
        ">If you would like to challenge\0"
        ">yourself, come to:\0"
        ">#B\x83\xb0 Soaring Sky Madness Compass#W\0"
        "\0"
        "I tried it by myself, but I just\0"
        "couldn't do it.\0"
#else
        ">This is a special even for all\0"
        ">Samurai players:\0"
        ">\"Master Sword Quiz Dungeon\"!\0"
        ">Only those who answer correctly\0"
        ">and follow the correct path to\0"
        ">the treasure: #GTonosama Sword#W!\0"
        ">If you would like to challenge\0"
        ">yourself, come to:\0"
        ">#B\x83\xb0 Soaring Sky Madness Compass#W\0"
        "\0"
        "I tried it by myself, but I just\0"
        "can't do it.\0"
#endif
        "\0"
        "I need your help.\0"
        "Would you mind helping me?\0"
        "\0"
        "\0",
    },
    {
        181,
        0,
        0,
        "Treasure",
        "Moonstone",
        7,
        3,
        "\0"
        "#GMoon Knife#W located.\0"
        "#B\x83\xb0 Dying Grieving Battlefield\0",
    },
    {
        182,
        0,
        0,
        "Giant Creature",
        "MIN@BANDAI",
        24,
        7,
        "\0"
        "There is a way to enter the body\0"
        "of the giant creature in the sky.\0"
#if GAME >= 2
        "To believe or not is up to you.\0"
        "Go to #Y\x83\xb0 Town#W and select:\0"
#else
        "To believe or not is upto you.\0"
        "Go to #Y\x83\xb0Town#W and select:\0"
#endif
        "#B\x83\xb0 Pulsating Sea of Cloud Whale#W!\0"
        "\0",
    },
    {
        183,
        1,
        0,
        "Recently",
        "BlackRose",
        15,
        4,
        "\0"
        "There's unusual weather\0"
        "all over the world, I wonder\0"
        "what's going on.\0",
        ReMail[128],
        ReMail[129],
    },
    {
        184,
        1,
        0,
        "RE: Really?",
        "BlackRose",
        15,
        7,
        "\0"
        ">Didn't know that.\0"
        "\0"
        "...I'm the one that's asking... \0"
#if GAME >= 2
        "Well, anyway, I guess it's\0"
#else
        "Well, anyway, I guess you it's\0"
#endif
        "kinda hard to say anything\0"
        "else :)\0",
        ReMail[130],
        ReMail[131],
    },
    {
        185,
        1,
        0,
        "RE: Unusual Weather",
        "BlackRose",
        15,
        6,
        "\0"
        "In the movies, they are like a\0"
        "precursor to something... you\0"
        "know there's meteors falling\0"
        "from the sky, or there's an\0"
        "earthquake...\0",
        ReMail[132],
        ReMail[133],
    },
    {
        186,
        1,
        0,
        "RE: Like Swarms?",
        "BlackRose",
        15,
        9,
        "\0"
        ">Unusual number of insects...\0"
        "\0"
        "Yeah, things like that. You know,\0"
        "there's locusts just all over the\0"
        "window...\0"
        "\0"
#if GAME >= 2
        "Woah... I'm getting goose bumps.\0"
#else
        "Woah...I'm getting goose bumps.\0"
#endif
        "\0",
        ReMail[134],
        ReMail[135],
    },
    {
        187,
        0,
        0,
        "RE: Adventure Movies",
        "BlackRose",
        15,
        13,
        "\0"
        ">There were all these bugs in\0"
        ">the entrance of the room with\0"
        ">a treasure box...\0"
        "\0"
        "Yeah, yeah... ewwww I can't stand\0"
        "things like crawl and wiggle and\0"
        "stuff. Those things wiggle their\0"
        "legs and bodies for no apparent\0"
        "reason. I can't handle things that\0"
        "wiggle around... I even got the\0"
        "sound they make in my head!!\0"
        "\0",
    },
    {
        188,
        1,
        0,
        "At school",
        "BlackRose",
        15,
        11,
        "\0"
        "I was talking to my friends and I\0"
        "found out that 4 out of 6 already\0"
        "have boyfriends! I can't believe\0"
        "it! And yes. I'm one of the two\0"
        "that doesn't have a boyfriend.\0"
        "So what? No one asked for your\0"
        "opinion.\0"
        "\0"
        "Wait a sec... ! Don't tell me that\0"
        "YOU already have a girlfriend!\0",
        ReMail[136],
        ReMail[137],
    },
    {
        189,
        0,
        0,
        "FYI",
        "BlackRose",
        15,
        10,
        "\0"
        "Let's get this straight. It's not\0"
        "that I'm unpopular, you know? I'm\0"
        "single by choice. I get asked out\0"
        "a lot, OK?! But unfortunately,\0"
        "all those guys that've asked me\0"
        "out aren't really my type... :)\0"
        "Anyway, just don't misjudge me\0"
        "based on your perceptions, OK?!\0"
        "\0",
    },
    {
        190,
        1,
        0,
        "Card Games",
        "Wiseman",
        9,
        6,
        "\0"
        "I'm infatuated with Card Games.\0"
        "How about you, #0?\0"
        "How do you feel about them?\0"
        "Do you like playing Card Games?\0"
        "\0",
        ReMail[138],
        ReMail[139],
    },
    {
        191,
        1,
        0,
        "RE: No",
        "Wiseman",
        9,
        6,
        "\0"
        ">I hate learning the rules...\0"
        "\0"
        "Well, I recommend trying it once.\0"
        "\0"
        "\0",
        ReMail[140],
        ReMail[141],
    },
    {
        192,
        1,
        0,
        "RE: What is it like?",
        "Wiseman",
        9,
        11,
        "\0"
        "They're called Digimon Card\0"
        "Battles. I hate it when I get\0"
        "attacked by MetalGreymon. It's\0"
        "hard to keep losing 2 points\0"
        "until it ends, you know? But\0"
        "I know that it costs a lot to\0"
        "summon MetalGreymon, so it\0"
        "can't come out too often.\0"
        "\0",
        ReMail[142],
        ReMail[143],
    },
    {
        193,
        1,
        0,
        "RE: Sounds interesting",
        "Wiseman",
        9,
        10,
        "\0"
        ">It sounds interesting...\0"
        "\0"
        "See? Digimon Card Battles are\0"
        "pretty intense. If you add more\0"
        "rules among the players, it\0"
        "makes it even more interesting.\0"
        "\0"
        "\0"
        "\0",
        ReMail[144],
        ReMail[145],
    },
    {
        194,
        0,
        0,
        "RE: Digimon Cards...",
        "Wiseman",
        9,
        9,
        "\0"
        ">I kinda wanna play it now...\0"
        "\0"
        "Let me know when you start.\0"
        "There are a lot of tricks to\0"
        "trade, so I'll help you out.\0"
        "\0"
        "\0",
    },
    {
        195,
        0,
        0,
        "Trading",
        "Wiseman",
        9,
        8,
        "\0"
        "#0, as your friend, \0"
#if GAME >= 2
        "I'd like to put all business\0"
        "aside and provide you with cheap\0"
        "items, but as the head of the\0"
        "trade guild that is just something\0"
        "I cannot do. Please understand.\0"
#else
        "I'd like to provide you with\0"
        "an item putting all business\0"
        "aside, but as the head, that\0"
        "is just something I cannot\0"
        "do. Please understand.\0"
#endif
        "\0",
    },
    {
        196,
        1,
        0,
        "The World",
        "Balmung",
        6,
        8,
        "\0"
        "I believe The World is a\0"
        "completely separate world.\0"
        "What's considered embarassing\0"
        "in the real world can be done\0"
#if GAME >= 2
        "in this other world without giving it\0"
        "much thought.\0"
#else
        "without giving much thought in\0"
        "this other world that exists.\0"
#endif
        "\0",
        ReMail[146],
        ReMail[147],
    },
    {
        197,
        1,
        0,
        "RE: Hmmm",
        "Balmung",
        6,
        6,
        "\0"
        ">You think so?\0"
        "\0"
        "That's what I think.\0"
        "\0"
        "\0",
        ReMail[148],
        ReMail[149],
    },
    {
        198,
        1,
        0,
        "RE: Yeah it might be",
        "Balmung",
        6,
        9,
        "\0"
        "Deception comes easily. Discerning\0"
        "the truth is what is essential.\0"
        "That is the power I lacked...\0"
        "Well, I was aware of it but chose\0"
        "to ignore it. What you saw of me\0"
        "a while ago was probably my true\0"
        "character.\0"
        "\0",
        ReMail[150],
        ReMail[151],
    },
    {
        199,
        1,
        0,
        "RE: That's not true",
        "Balmung",
        6,
        12,
        "\0"
        ">I don't think it's easy for people\0"
        ">to get to know each other. But\0"
        ">now, we're aiming for the same\0"
        ">goal. I think that's good enough.\0"
        "\0"
        "Right. But is it really possible\0"
        "to understand one another?\0"
        "\0"
        "\0"
        "\0",
        ReMail[152],
        ReMail[153],
    },
    {
        200,
        0,
        0,
        "RE: I don't know",
        "Balmung",
        6,
        8,
        "\0"
        ">I don't really  know. But I think\0"
        ">it's possible to think of one\0"
        ">another.\0"
        "\0"
        "To think of one another... \0"
        "I guess that's where it starts.\0"
        "\0",
    },
    {
        201,
        0,
        0,
        "Actually",
        "Balmung",
        6,
        5,
        "\0"
        "The more time I spend with you,\0"
        "the more you're starting to smell\0"
        "like Orca. Catch my drift? \0"
        "\0",
    },
    {
        202,
        1,
        0,
        "Fair eyes",
        "Piros",
        8,
        7,
        "\0"
        "I'm accompanied by calamari and\0"
        "pickled plums on my journeys, but\0"
        "can they really be considered my\0"
        "friends...? 'Tis an odd thought.\0"
        "How do you define friendship?\0"
        "\0",
        ReMail[154],
        ReMail[155],
    },
    {
        203,
        1,
        0,
        "RE: Friendship",
        "Piros",
        8,
        10,
        "\0"
        ">I'll have to think about that\0"
        ">one...\0"
        "\0"
        "You amaze me, fair eyes!\0"
        "That is how it goes. You\0"
        "must have consideration for\0"
        "others, as that is where it\0"
        "all begins.\0"
        "\0",
        ReMail[156],
        ReMail[157],
    },
    {
        204,
        1,
        0,
        "RE: No... ",
        "Piros",
        8,
        9,
        "\0"
        ">I didn't mean to think about it in\0"
        ">that way... oh well. :-)\0"
        "\0"
        "Such an honest lad!\0"
        "\0"
        "Now that is the quality I admire\0"
        "in you!!!\0"
        "\0",
        ReMail[158],
        ReMail[159],
    },
    {
        205,
        0,
        0,
        "RE: Friendship",
        "Piros",
        8,
        15,
        "\0"
        ">So is friendship when you can\0"
        ">tell the other person anything?\0"
        "\0"
        "Hmmm...that is true, but at the\0"
        "same time, it is not. Being\0"
        "friends should not necessarily\0"
#if GAME >= 2
        "entail the divulgence of secrets.\0"
#else
        "entail the divlugence of secrets.\0"
#endif
        "There are things you should not\0"
        "reveal, especially because you\0"
        "are friends...\0"
        "\0"
        "There is an honor code to abide\0"
        "by; understand, my friend?\0"
        "\0",
    },
    {
        206,
        0,
        0,
        "Twilight Messengers",
        "Piros",
        8,
        6,
        "\0"
        "Our combination play has reached\0"
        "heavenly heights, but let us\0"
        "exceed all expectations and\0"
        "devote ourselves even more!\0"
        "\0",
    },
    {
        207,
        1,
        0,
        "Musashi",
        "Sanjuro",
        4,
        3,
        "\0"
        "Do you know Musashi?\0"
        "\0",
        ReMail[160],
        ReMail[161],
    },
    {
        208,
        1,
        0,
        "Musashi 2",
        "Sanjuro",
        4,
        5,
        "\0"
        "I found out about this guy from\0"
        "Mr. Mifune's movies, but it seems\0"
        "like he really existed.\0"
        "\0",
        ReMail[162],
        ReMail[163],
    },
    {
        209,
        1,
        0,
        "RE: Yeah",
        "Sanjuro",
        4,
        9,
        "\0"
        ">He's ambidextrous like me.\0"
        ">Of course, a little different from\0"
        ">me. :-)\0"
        "\0"
        "Being ambidextrous... I really had\0"
#if GAME >= 2
        "to think about that when choosing my\0"
#else
        "to think about that when chosing my\0"
#endif
        "class...\0"
        "\0",
        ReMail[164],
        ReMail[165],
    },
    {
        210,
        0,
        0,
        "RE: Ambidextrous",
        "Sanjuro",
        4,
        12,
        "\0"
        ">Samurai fits you best. I hope you\0"
        ">can be an ambidextrous samurai.\0"
        "\0"
        "Indeed. When there is a new version\0"
        "of The World, I hope they have a\0"
        "samurai that's ambidextrous. Maybe\0"
        "I'll e-mail the guys at CC Corp and\0"
        "request that.\0"
        "\0"
        "\0",
    },
    {
        211,
        0,
        0,
        "An American",
        "Sanjuro",
        4,
        14,
        "\0"
        "I'm an American living in South\0"
        "Dakota. I've been interested in\0"
        "samurais ever since watching\0"
        "movies featuring Mr. Mifune.\0"
        "Here, I teach Japanese to the\0"
        "local kids as a volunteer.\0"
        "Since I've used most of the\0"
        "samurai movies as lessons, the\0"
        "kids now talk like warriors. :-)\0"
        "In my next mail, I'm going to\0"
        "write the way Sanjuro would\0"
        "speak.\0",
    },
    {
        212,
        1,
        0,
        "Cats",
        "Gardenia",
        13,
        3,
        "\0"
        "I like cats.\0"
        "\0",
        ReMail[166],
        ReMail[167],
    },
    {
        213,
        1,
        0,
        "RE: Cute",
        "Gardenia",
        13,
        6,
        "\0"
        ">Cats are so cute.\0"
        "\0"
        "I don't feel the same way.\0"
        "\0"
        "\0",
        ReMail[168],
        ReMail[169],
    },
    {
        214,
        1,
        0,
        "RE: What about them?",
        "Gardenia",
        13,
        6,
        "\0"
        ">Do you like their meowing?\0"
        "\0"
        "No, their lifestyle and attitude.\0"
        "\0"
        "\0",
        ReMail[170],
        ReMail[171],
    },
    {
        215,
        0,
        0,
        "RE: Don't kiss up?",
        "Gardenia",
        13,
        9,
        "\0"
        ">Like how they're whimsical and\0"
        ">they don't listen to you?\0"
        "\0"
        "Cats play favorites with people\0"
        "who feed them. They lead a very\0"
        "uncomplicated life and I like\0"
        "that.\0"
        "\0",
    },
    {
        216,
        0,
        0,
        "Be strong",
        "Gardenia",
        13,
        4,
        "\0"
        "Become strong.\0"
        "That way, I can...\0"
        "\0",
    },
    {
        217,
        1,
        0,
        "Dinner!",
        "Natsume",
        11,
        6,
        "\0"
        "Yesterday was my mom's birthday,\0"
        "so I cooked dinner.\0"
        "\0"
        "Let's see, I made cheese burgers.\0"
        "They were actually pretty good.\0",
        ReMail[172],
        ReMail[173],
    },
    {
        218,
        1,
        0,
        "RE: Food",
        "Natsume",
        11,
        11,
        "\0"
        ">I wanna try sometime...\0"
        "\0"
        "Sometimes, when my mom is late,\0"
#if GAME >= 2
        "I'll fix dinner. Nothing special:\0"
        "just things like spaghetti or\0"
        "hamburgers, curry with rice,\0"
        "stuff life that. :)\0"
#else
        "I'll fix dinner. Nothing special;\0"
        "just things like spaghetti or\0"
        "hamburgers, curry  with rice,\0"
        "stuff like that. :) \0"
#endif
        "\0"
        "I'm an OK cook, I guess... \0"
        "\0",
        ReMail[174],
        ReMail[175],
    },
    {
        219,
        1,
        0,
        "RE: Good enough!",
        "Natsume",
        11,
        10,
        "\0"
        ">I love all three.\0"
        "\0"
        "I have an appreciation for\0"
        "cooking now. When I talk to\0"
        "you, I feel a different side\0"
        "of me coming out. So, #0,\0"
        "what's your favorite dish?\0"
        "\0"
        "\0",
        ReMail[176],
        ReMail[177],
    },
    {
        220,
        0,
        0,
        "RE: Beef Stew",
        "Natsume",
        11,
        9,
        "\0"
        ">I like one with bunch of flavors.\0"
        "\0"
        "It's hard to make... :)\0"
        "\0"
        "The balance of shoyu and sweet\0"
        "sake is key...If it turns out good,\0"
        "then I'll have you over to taste it.\0"
        "\0",
    },
    {
        221,
        0,
        0,
        "Um... ",
        "Natsume",
        11,
        8,
        "\0"
        "BlackRose, you're so full of\0"
        "energy and you're so cool!\0"
        "Compared to you, I'm really dull.\0"
        "I guess #0 prefers\0"
        "you over me...\0"
        "\0"
        "Right?\0",
    },
    {
        222,
        1,
        0,
        "Pup",
        "Moonstone",
        7,
        2,
        "\0"
        "... \0",
        ReMail[178],
        ReMail[179],
    },
    {
        223,
        1,
        0,
        "RE: Dog?",
        "Moonstone",
        7,
        12,
        "\0"
        ">What about it?\0"
        "\0"
        "You're not supposed to weight\0"
        "train everyday. Today, I jogged\0"
        "around my neighborhood. There's\0"
        "this young pup that always follows\0"
        "me around everywhere. I hate it.\0"
        "I can't concentrate at all when\0"
        "it's around.\0"
        "\0"
        "\0",
        ReMail[180],
        ReMail[181],
    },
    {
        224,
        1,
        0,
        "RE: Puppies",
        "Moonstone",
        7,
        10,
        "\0"
        ">Puppies are so cute. I always\0"
        ">smile when I feel how cuddly they\0"
        ">are.\0"
        "\0"
        "That puppy always jogs with me\0"
        "for 30 minutes. It's impressive.\0"
        "\0"
        "He's a fine pup.\0"
        "\0",
        ReMail[182],
        ReMail[183],
    },
    {
        225,
        0,
        0,
        "RE: 30 minutes!!",
        "Moonstone",
        7,
        9,
        "\0"
        ">Dogs have stamina.\0"
        "\0"
        "Today I gave the puppy some fish\0"
        "sausage. But he ate it in two\0"
        "bites... He'd better learn to chew\0"
        "or he'll get sick...\0"
        "\0"
        "\0",
    },
    {
        226,
        0,
        0,
        "No subject",
        "Moonstone",
        7,
        3,
        "\0"
        "You are interesting to be with.\0"
        "\0",
    },
    {
        227,
        1,
        0,
        "My life",
        "Marlo",
        3,
        7,
        "\0"
        "Go home after normal routines.\0"
        "Take a scalding hot shower.\0"
        "Drink ice cold beer on an empty\0"
        "stomach. This is the only moment\0"
        "I feel in touch with myself.\0"
        "\0",
        ReMail[184],
        ReMail[185],
    },
    {
        228,
        1,
        0,
        "RE: Coolness",
        "Marlo",
        3,
        9,
        "\0"
        ">That just sounds totally cool!\0"
        "\0"
        "It ain't cool. I'm just a lonely\0"
        "guy who can't be himself unless\0"
        "he's alone.\0"
        "\0"
        "\0"
        "\0",
        ReMail[186],
        ReMail[187],
    },
    {
        229,
        1,
        0,
        "RE: Sounds Like",
        "Marlo",
        3,
        11,
        "\0"
        ">hard core cop shows.\0"
        "\0"
        "Not true. Those guys never\0"
        "admit defeat. They'd go down\0"
        "fighting to the end. I can\0"
        "never be like that, I'm more\0"
        "of a wannabe.\0"
        "\0"
        "\0"
        "\0",
        ReMail[188],
        ReMail[189],
    },
    {
        230,
        0,
        0,
        "RE: Wannabe",
        "Marlo",
        3,
        17,
        "\0"
        ">Yeah, those guys are really\0"
        ">cool, but it's hard to get to\0"
        ">know them and stuff, you know?\0"
        ">Wannabe's on the other hand, I\0"
        ">think I can be friends with,\0"
        ">because you're not lying to \0"
        ">yourself.\0"
        "\0"
        "Reality is different from\0"
        "fantasy. As for me, I don't\0"
        "fall under either extremes...\0"
        "Which is precisely why I'm a\0"
        "wannabee.\0"
        "\0"
        "But I'm satisfied. I have no\0"
        "complaints.\0",
    },
    {
        231,
        0,
        0,
        "Weirdo",
        "Marlo",
        3,
        10,
        "\0"
        "You're one weird kid. How can\0"
        "you be so serious in a game\0"
        "like this?\0"
        "\0"
        "It's a fake world, there's no\0"
        "reason to be serious.\0"
        "\0"
        "You really are strange, you\0"
        "know that?\0",
    },
#if GAME >= 2
    {
        232,
        1,
        0,
        "High School",
        "Rachel",
        12,
        9,
        "\0"
        "I joined badminton as soon as I\0"
        "got into high school. Well, I was\0"
        "actually forced to join...\0"
        "\0"
        "Anyway, #0, if you're\0"
        "thinking of joining a club, I\0"
        "think you should know what you\0"
        "want to do.\0",
        ReMail[190],
        ReMail[191],
    },
#else
    {
        232,
        1,
        0,
        "Highschool",
        "Rachel",
        12,
        9,
        "\0"
        "I joined badminton as soon as I\0"
        "got into highschool. Well, I was\0"
        "actually forced to join...\0"
        "\0"
        "Anyway, #0, if you're\0"
        "thinking of joining a club, I\0"
        "think you should know what you\0"
        "want to do.\0",
        ReMail[190],
        ReMail[191],
    },
#endif
    {
        233,
        1,
        0,
        "RE: Badminton?",
        "Rachel",
        12,
        12,
        "\0"
        ">Isn't it pretty brutal?\0"
        "\0"
        "Yeah, totally. Whenever I hit the\0"
        "shuttle, it falls apart. I didn't\0"
        "want to be so destructive, so I\0"
        "thought I'd sign up for something\0"
        "more feminine. And that was it;\0"
        "that's when I started started\0"
        "that dessert class.\0"
        "\0"
        "\0",
        ReMail[192],
        ReMail[193],
    },
    {
        234,
        1,
        0,
        "RE: Too dry",
        "Rachel",
        12,
        18,
        "\0"
        ">How can you go to a class\0"
        ">like that? It's so dry and\0"
        ">hot... how can you\0"
        ">concentrate?\0"
        "\0"
#if GAME >= 2
        "That's \"desert,\" you idiot. Stop\0"
#else
        "That's \"desert\", you idiot. Stop\0"
#endif
        "with your lame jokes already.\0"
        "Anyway, so in the dessert class,\0"
        "the instructor makes you bake\0"
        "all these complicated foreign\0"
        "desserts. One time, I got so\0"
        "frustrated, I threw a pie in the\0"
        "instructor's face...! That's when\0"
        "I learned that cooking is not for\0"
        "me... and that's why I signed up\0"
        "for the art class instead.\0"
        "\0",
        ReMail[194],
        ReMail[195],
    },
    {
        235,
        0,
        0,
        "RE: Art class",
        "Rachel",
        12,
        19,
        "\0"
        ">Say, that's the class where they\0"
        ">teach you how to pull out doves\0"
        ">and bunnies from hats, right?\0"
        "\0"
        "Um...\0"
        "That's magic, my friend.\0"
        "It's different from art...\0"
        "\0"
        "Say, I used to be in an\0"
        "artistic gym class and the\0"
        "classes were torture... Had\0"
        "to do all sorts of exercises.\0"
        "My arms and hands were so tired\0"
        "and cramped that I couldn't\0"
        "even lift a pencil. \0"
        "\0"
        "I tell ya, that was the worst\0"
        "class I ever had to take.\0",
    },
    {
        236,
        0,
        0,
        "Rules",
        "Rachel",
        12,
        7,
        "\0"
        "No trust, no business. You\0"
        "better not hide anything from\0"
        "me, you got it?\0"
        "\0"
        "\0"
        "\0",
    },
    {
        237,
        1,
        0,
        "Books",
        "Nuke Usagimaru",
        5,
        5,
        "\0"
        "Comedians need to read books, so\0"
        "I started last week, but I can't\0"
        "seem to finish it...\0"
        "\0",
        ReMail[196],
        ReMail[197],
    },
    {
        238,
        1,
        0,
        "RE: I see",
        "Nuke Usagimaru",
        5,
        6,
        "\0"
        ">That's gonna be a long series.\0"
        ">Who's the author?\0"
        "\0"
        "Someone by the name of Webster.\0"
        "\0",
        ReMail[198],
        ReMail[199],
    },
    {
        239,
        1,
        0,
        "RE: I see",
        "Nuke Usagimaru",
        5,
        5,
        "\0"
        ">A language book, eh?\0"
        "\0"
#if GAME >= 2
        "I'm still on the \"C's.\"\0"
#else
        "I'm still on the \"C's\".\0"
#endif
        "\0",
        ReMail[200],
        ReMail[201],
    },
    {
        240,
        0,
        0,
        "RE: Man!",
        "Nuke Usagimaru",
        5,
        6,
        "\0"
        ">You've still got so much to go!\0"
        "\0"
        "I'm trying to finish reading, but\0"
        "they're coming out with the new\0"
        "edition of the dictionary.\0",
    },
    {
        241,
        0,
        0,
        "Talent",
        "Nuke Usagimaru",
        5,
        6,
        "\0"
        "You seem pretty shy, but you\0"
        "end up taking the limelight.\0"
        "\0"
        "You got talent, kid. :)\0"
        "\0",
    },
    {
        242,
        1,
        0,
        "Greetings",
        "Terajima Ryoko",
        14,
        9,
        "\0"
        "I'd like to take this time to\0"
        "thank you for your help. I'm not\0"
        "accustomed to this, so I entered\0"
        "my real name, Ryoko Terajima. I\0"
        "attend Saiba High School and am\0"
        "currently a junior in class 8.\0"
        "It was very nice meeting you.\0"
        "\0",
        ReMail[202],
        ReMail[203],
    },
    {
        243,
        1,
        0,
        "Not at all",
        "Terajima Ryoko",
        14,
        12,
        "\0"
        ">Saiba All-Female College High\0"
        ">School... sounds impressive.\0"
        "\0"
        "Yes, I know, but... it really\0"
        "isn't that bad.\0"
        "\0"
        "People tend to say that since\0"
        "many students are taken to and\0"
        "from school in very expensive\0"
        "and fancy cars...\0"
        "\0",
        ReMail[204],
        ReMail[205],
    },
    {
        244,
        1,
        0,
        "RE: I see",
        "Terajima Ryoko",
        14,
        12,
        "\0"
        ">It's a stereotype.\0"
        "\0"
        "My father is very strict and he'll\0"
        "only drop us off 200m in front\0"
        "of the school.\0"
        "\0"
        "But there are some parents who'll\0"
        "only drop their kids off 400m in\0"
        "front. Talk about strict...\0"
        "\0",
        ReMail[206],
        ReMail[207],
    },
    {
        245,
        0,
        0,
        "RE: Field Trip",
        "Terajima Ryoko",
        14,
        13,
        "\0"
        ">I heard that you guys go to\0"
        ">really great places on your\0"
        ">field trip. So where do you\0"
        ">guys go?\0"
        "\0"
        "It's not official yet, but I've\0"
        "heard we might go somewhere\0"
        "north to see the auroras. And\0"
        "going to Hawaii afterward to\0"
        "warm us up from the cold. I\0"
        "wonder what gifts I can get\0"
        "from the North Pole.\0",
    },
    {
        246,
        0,
        0,
        "Friends",
        "Terajima Ryoko",
        14,
        5,
        "\0"
        "The only male friend I have is you,\0"
        "#0. I hope we can\0"
        "continue to be friends for a long\0"
        "time.\0",
    },
    {
        247,
        0,
        0,
        "Got time?",
        "Marlo",
        3,
        4,
        "\0"
        "Accompany me to:\0"
        "#B\x83\xb6 Collapsed Traveler's Fort\0"
        "That's all.\0",
    },
    {
        248,
        0,
        0,
        "Rescue Service",
        "Rachel",
        12,
        23,
        "\0"
        "From now on, we can't be wasting\0"
        "time trading items here and there.\0"
        "\0"
        "The hero's gotta rush into them\0"
        "dungeons and rescue players.\0"
        "That's what's gotta happen, see?\0"
        "\0"
        "Doncha think this is a dream job?\0"
        "Getting paid to be loved by\0"
        "everyone and all...\0"
        "\0"
        "When I placed an ad over the\0"
        "BBS, I immediately got a call.\0"
        "\0"
        "The client's supposed to be at\0"
#if GAME >= 2
        "#B\x83\xb0 Nameless Psuedo Sea of Sand.\0"
#else
        "#B\x83\xb0 Nameless Pseudo Sea of Sand\0"
#endif
        "\0"
        "\0"
        "There's probably a bunch of\0"
        "powerful monsters, so I'd better\0"
        "get going!\0"
        "#B\0",
    },
#if GAME >= 2
    {
        249,
        0,
        0,
        "Corrupt Player",
        "Piros",
        8,
        22,
        "\0"
        "Greetings, fair eyes. My friend\0"
        "has been wailing that he was\0"
        "terrorized by a player in:\0"
        "#B\x83\xb0 Unmatched Worst Abyss#W.\0"
        "\0"
        "It seems that this one lies low\0"
        "in the dungeon and tries to sell\0"
        "itmes to players that are\0"
        "exhausted from battle for a high\0"
        "price... I cannot let such cruel\0"
        "behavior go unpunished!\0"
        "\0"
        "So I've decided to take the matter\0"
        "into my own hands. Fair eyes, I\0"
        "believe you realize my pain and\0"
        "long to help. But fear not, as\0"
        "fear is useless. Of course, I will\0"
        "take your help. Now, let the stars,\0"
        "the moon, and the sun shine above\0"
        "you and light your path wherever\0"
        "you may go.\0",
    },
    {
        250,
        1,
        0,
        "A thought",
        "BlackRose",
        15,
        7,
        "\0"
        "Everyone's so good at the game.\0"
        "When I first started, I couldn't\0"
        "even walk straight, so I was\0"
        "pretty worried whether or not I\0"
        "could get through the game.\0"
        "\0",
        ReMail[208],
        ReMail[209],
    },
    {
        251,
        1,
        0,
        "Newbies",
        "BlackRose",
        15,
        8,
        "\0"
        ">I felt lonely too.\0"
        "\0"
        "That's right, you were still a\0"
        "a newbie back then, weren't you?\0"
        "Orca was knocked out cold and...\0"
        "\0"
        "\0",
        ReMail[210],
        ReMail[211],
    },
    {
        252,
        1,
        0,
        "RE: But",
        "BlackRose",
        15,
        9,
        "\0"
        ">Why did you ask me to come along?\0"
        "\0"
        "Hmmm... I wonder why?\0"
        "I think... well... \0"
        "\0"
        "I dunno. It's an amazing\0"
        "situation if you think about\0"
        "it... :)\0",
        ReMail[212],
        ReMail[213],
    },
    {
        253,
        0,
        0,
        "RE: The Incident",
        "BlackRose",
        15,
        13,
        "\0"
        ">Tell me only if you feel like it,\0"
        ">but were you watching when your\0"
        ">brother was in a coma?\0"
        "\0"
        "Yeah, I was watching from afar. My\0"
        "brother told me to select some\0"
        "words, so I chose \"Hidden\"\0"
        "\"Forbidden\" \"Holy Ground\" and\0"
        "the next thing you know, all\0"
        "those things just started\0"
        "happening.\0"
        "\0",
    },
#else
    {
        249,
        1,
        0,
        "A thought",
        "BlackRose",
        15,
        7,
        "\0"
        "Everyone's so good at the game.\0"
        "When I first started, I couldn't\0"
        "even walk straight, so I was\0"
        "pretty worried whether or not I\0"
        "could get through the game.\0"
        "\0",
        ReMail[208],
        ReMail[209],
    },
    {
        250,
        1,
        0,
        "Newbies",
        "BlackRose",
        15,
        8,
        "\0"
        ">I felt lonely too.\0"
        "\0"
        "That's right, you were still a\0"
        "a newbie back then, weren't you?\0"
        "Orca was knocked out cold and...\0"
        "\0"
        "\0",
        ReMail[210],
        ReMail[211],
    },
    {
        251,
        1,
        0,
        "RE: But",
        "BlackRose",
        15,
        9,
        "\0"
        ">Why did you ask me to come along?\0"
        "\0"
        "Hmmm... I wonder why?\0"
        "I think... well... \0"
        "\0"
        "I dunno. It's an amazing\0"
        "situation if you think about\0"
        "it... :)\0",
        ReMail[212],
        ReMail[213],
    },
    {
        252,
        0,
        0,
        "RE: The Incident",
        "BlackRose",
        15,
        13,
        "\0"
        ">Tell me only if you feel like it,\0"
        ">but were you watching when your\0"
        ">brother was in a coma?\0"
        "\0"
        "Yeah, I was watching from afar. My\0"
        "brother told me to select some\0"
        "words, so I chose \"Hidden\"\0"
        "\"Forbidden\" \"Holy Ground\" and\0"
        "the next thing you know, all\0"
        "those things just started\0"
        "happening.\0"
        "\0",
    },
    {
        253,
        0,
        0,
        "Corrupt Player",
        "Piros",
        8,
        22,
        "\0"
        "Greetings, fair eyes. My friend\0"
        "has been wailing that he was\0"
        "terrorized by a player in:\0"
        "#B\x83\xb0 Unmatched Worst Abyss#W.\0"
        "\0"
        "It seems that this one lies low\0"
        "in the dungeon and tries to sell\0"
        "itmes to players that are\0"
        "exhausted from battle for a high\0"
        "price... I cannot let such cruel\0"
        "behavior go unpunished!\0"
        "\0"
        "So I've decided to take the matter\0"
        "into my own hands. Fair eyes, I\0"
        "believe you realize my pain and\0"
        "long to help. but fear not, as\0"
        "fear is useless. Of course, I will\0"
        "take you help. Now, let the stars,\0"
        "the moon, and the sun shine above\0"
        "you and light your path wherever\0"
        "you may go.\0",
    },
#endif
    {
        254,
        1,
        0,
        "You know",
        "BlackRose",
        15,
        8,
        "\0"
        "Recently (even during class),\0"
        "I wonder what #0\0"
        "is up to?\0"
        "\0"
        "Isn't that really weird?! I\0"
        "mean, I've never even met\0"
        "you!\0",
        ReMail[214],
        ReMail[215],
    },
    {
        255,
        0,
        0,
        "Wrap!",
        "BlackRose",
        15,
        13,
        "\0"
        "Kaz's recovered and everyone's\0"
        "pretty much settled down, so how\0"
        "about having a wrap party? I don't\0"
        "know if everyone can make it, but\0"
        "whoever can drop by is welcome.\0"
        "Whaddya think?! Kaz and Orca were\0"
        "hospitalized in the same hospital,\0"
        "so I guess we're neighbors. You\0"
        "know what? I think I may be in\0"
        "love with you.\0"
        "\0"
        "Just kidding. Ha!\0",
    },
    {
        256,
        1,
        0,
        "Work at home",
        "Mistral",
        16,
        5,
        "\0"
        "I'm doing some admin work at home,\0"
        "but I get all these telemarketing\0"
        "calls while I'm trying to work and\0"
        "it's so annoying... :(\0",
        ReMail[216],
        ReMail[217],
    },
    {
        257,
        1,
        0,
        "RE: Well",
        "Mistral",
        16,
        6,
        "\0"
        ">it's their job... :-)\0"
        "\0"
        "Yeah, but... :/\0"
        "\0"
        "\0",
        ReMail[218],
        ReMail[219],
    },
    {
        258,
        1,
        0,
        "RE: Pretend",
        "Mistral",
        16,
        9,
        "\0"
        "Well, if I think it's a delivery\0"
        "or work related, I tend to\0"
        "answer it... but if it's before a\0"
        "deadline, I'll use the machine.\0"
        "Well, I guess it beats commuting\0"
        "on the train every morning. It\0"
        "doesn't matter how you look...\0"
        ":D\0",
        ReMail[220],
        ReMail[221],
    },
    {
        259,
        1,
        0,
        "RE: Hair",
        "Mistral",
        16,
        9,
        "\0"
        ">Mistral with messed up hair...\0"
        ">that's kinda cute ;-)\0"
        "\0"
        "Not as cute as the character, but\0"
        "I had it going on when I was a\0"
        "little younger...\0"
        "\0"
        "\0",
        ReMail[222],
        ReMail[223],
    },
    {
        260,
        0,
        0,
        "RE: Age",
        "Mistral",
        16,
        12,
        "\0"
        ">How old are you? I'm in 8th grade.\0"
        ">\0"
        ">Oh, wait. I'm not supposed to ask\0"
        ">a woman about her age right? :-)\0"
        "\0"
        "Hey YOU! :P\0"
        "That's right; you're not supposed\0"
        "to ask about age...! Haha, let's\0"
        "just say late twenties. ;)\0"
        "\0"
        "\0",
    },
    {
        261,
        0,
        0,
        "In a bit",
        "Mistral",
        16,
        5,
        "\0"
        "Why don't you come over for dinner\0"
        "once things calm down for me with\0"
        "the baby. I'll fix a feast!\0"
        "\0",
    },
    {
        262,
        0,
        0,
        "Found",
        "Moonstone",
        7,
        7,
        "\0"
        "Found a great place to level up.\0"
        "B1 was the extent I could go by\0"
        "myself, but with you, I'm sure we\0"
        "can go to the deepest level.\0"
        "Come with me to:\0"
        "#B\x83\xb0 Breezing Sage's Walkway#W.\0",
    },
    {
        263,
        1,
        0,
        "Lima Beans",
        "Wiseman",
        9,
        6,
        "\0"
        "I hate lima beans but I love\0"
        "tofu and edamame. I wonder\0"
        "why I only dislike lima\0"
        "beans...\0"
        "\0",
        ReMail[224],
        ReMail[225],
    },
    {
        264,
        1,
        0,
        "RE: That's not good",
        "Wiseman",
        9,
        8,
        "\0"
        ">If you don't eat right, you'll get\0"
        ">sick later on in life. ;-)\0"
        "\0"
        "I know that, but...\0"
        "you know...\0"
        "\0"
        "\0",
        ReMail[226],
        ReMail[227],
    },
    {
        265,
        1,
        0,
        "RE: Friend",
        "Wiseman",
        9,
        9,
        "\0"
        "In additon to lima beans, I really\0"
        "don't like carrots either. But\0"
        "yesterday when I was eating curry,\0"
        "I accidentally ate some carrots...\0"
        "but it wasn't as bad as I thought\0"
        "it would be... I really don't know\0"
        "why I hated them.\0"
        "\0",
        ReMail[228],
        ReMail[229],
    },
    {
        266,
        1,
        0,
        "RE: Food",
        "Wiseman",
        9,
        12,
        "\0"
        ">I couldn't eat mushrooms before,\0"
        ">but when I actually tried, it was\0"
        ">pretty good.\0"
        "\0"
        "After that, I started craving\0"
        "carrots. It's so weird.\0"
        "\0"
        "I hated them without even trying\0"
        "them. Now if I can only eat lima\0"
        "beans, I won't have any problems\0"
        "with school lunch.\0",
        ReMail[230],
        ReMail[231],
    },
    {
        267,
        0,
        0,
        "RE: Corn",
        "Wiseman",
        9,
        10,
        "\0"
        ">Why don't you eat it with corn\0"
        ">or apple sauce?\0"
        "\0"
        "We don't get corn or apple sauce\0"
        "for lunch, but I'll try it at\0"
        "home. I'll be able to eat it\0"
        "when I get used to it.\0"
        "\0"
        "\0",
    },
    {
        268,
        0,
        0,
        "Come support me!",
        "Wiseman",
        9,
        8,
        "\0"
        "I'm going to a soccer match held\0"
        "at a local grade school.\0"
        "#0, if you're free,\0"
        "why don't you come support us?\0"
        "BTW, I'm a midfielder.\0"
        "No. 8 of the Atami Dolphins!\0"
        "\0",
    },
    {
        269,
        1,
        0,
        "Question",
        "Balmung",
        6,
        6,
        "\0"
        "Hypothetical question. #0,\0"
        "if you were asked out by a\0"
        "girl you've never even talked\0"
        "to, what would you do?\0"
        "\0",
        ReMail[232],
        ReMail[233],
    },
    {
        270,
        1,
        0,
        "RE: As a Friend",
        "Balmung",
        6,
        8,
        "\0"
        ">Isn't that a good answer?\0"
        "\0"
        "True, but that doesn't solve\0"
        "the underlying problem.\0"
        "\0"
        "Don't you agree?\0"
        "\0",
        ReMail[234],
        ReMail[235],
    },
    {
        271,
        1,
        0,
        "RE: Honestly",
        "Balmung",
        6,
        8,
        "\0"
        "That's how I feel too, but she's\0"
        "younger than me.\0"
        "\0"
        "I really don't understand women.\0"
        "Something like this happened\0"
        "before and when I turned her\0"
        "down, she just started crying.\0",
        ReMail[236],
        ReMail[237],
    },
    {
        272,
        1,
        0,
        "RE: It's hard",
        "Balmung",
        6,
        10,
        "\0"
        ">Even if you honestly say it, it\0"
        ">doesn't change the fact that\0"
        ">she's going to be sad...\0"
        "\0"
        "Right.\0"
        "\0"
        "But I don't want to lie\0"
        "about it...\0"
        "\0",
        ReMail[238],
        ReMail[239],
    },
    {
        273,
        0,
        0,
        "RE: Understand",
        "Balmung",
        6,
        10,
        "\0"
        ">I'm sure she'll understand if you\0"
        ">honestly tell her your feelings.\0"
        "\0"
        "#0, after talking with\0"
        "you, I've decided to tell the\0"
        "truth. And if they're serious,\0"
        "then I have to respect that and\0"
        "act properly.\0"
        "\0",
    },
    {
        274,
        0,
        0,
        "Join me?",
        "Balmung",
        6,
        6,
        "\0"
        "Got a new bike.\0"
        "\0"
        "Wanna go for a ride sometime?\0"
        "But you know... you'll have\0"
        "to sit behind me though.\0",
    },
    {
        275,
        1,
        0,
        "Fair eyes",
        "Piros",
        8,
        6,
        "\0"
        "As we get closer to our deadline,\0"
        "I keep thinking how great it\0"
        "would be to have a time machine.\0"
        "How do you define life, my boy?\0"
        "\0",
        ReMail[240],
        ReMail[241],
    },
    {
        276,
        1,
        0,
        "RE: Time Machine",
        "Piros",
        8,
        16,
        "\0"
        ">I don't know about the meaning of\0"
        ">life, but I've thought about a\0"
        ">time machine.\0"
        "\0"
        "Oooooh, fair eyes! My friend!\0"
        "\0"
        "I've always given this thought.\0"
        "If a time machine were to be\0"
        "created, then this moment, right\0"
        "now, should exist right here!\0"
        "Right?\0"
        "\0"
        "Do you follow?\0"
        "\0",
        ReMail[242],
        ReMail[243],
    },
    {
        277,
        1,
        0,
        "RE: Maybe",
        "Piros",
        8,
        11,
        "\0"
        ">It already exsists.\0"
        "\0"
        "You are really optimistic! As\0"
        "long as the young ones continue\0"
        "to dream, there's hope for the\0"
        "future. The time machine might\0"
        "not be too far away...\0"
        "\0"
        "Ahahahahaha!\0"
        "\0",
        ReMail[244],
        ReMail[245],
    },
    {
        278,
        0,
        0,
        "Curious...",
        "Piros",
        8,
        11,
        "\0"
#if GAME >= 2
        "My apologies! It's starting to get\0"
#else
        "My apologies! It's staring to get\0"
#endif
        "really busy to the point where\0"
        "it's not funny anymore...\0"
        "\0"
        "Bugs, bugs, and more bugs! They're\0"
        "EVERYWHERE!\0"
        "\0"
        "It's all because of the bugs!\0"
        "Fair eyes, listen to me; I must\0"
        "vanquish them!\0",
    },
    {
        279,
        0,
        0,
        "Um...",
        "Piros",
        8,
        4,
        "\0"
        "I just recently noticed, but...\0"
        "am I in your way?\0"
        "\0",
    },
    {
        280,
        1,
        0,
        "Red Beard",
        "Sanjuro",
        4,
        4,
        "\0"
        "Wanna hear about a movie called,\0"
        "Red Beard?\0"
        "\0",
        ReMail[246],
        ReMail[247],
    },
    {
        281,
        1,
        0,
        "RE: Yeah",
        "Sanjuro",
        4,
        13,
        "\0"
        ">Let me hear about it!\0"
        "\0"
        "Well, Mr. Mifune makes an\0"
        "appearance in this film as\0"
        "well. It's a period piece,\0"
        "but he isn't a samurai in\0"
        "this one; he's a doctor\0"
        "named Red Beard. I love\0"
        "samurai movies, so I was\0"
        "disappointed at first, but\0"
        "he was oh so cool...\0"
        "\0",
        ReMail[248],
        ReMail[249],
    },
    {
        282,
        1,
        0,
        "RE: What kind?",
        "Sanjuro",
        4,
        13,
        "\0"
        ">It's not a samurai period piece,\0"
        ">right? What kind of a story is it?\0"
        "\0"
        "Hmm... it's hard to describe it in\0"
        "few words. \0"
        "\0"
        "There's this poor doctor named Red\0"
        "Beard who treats patients with his\0"
        "young residents. Actually, it's too\0"
        "difficult to explain, I really\0"
        "recommend watching the movie.\0"
        "\0",
        ReMail[250],
        ReMail[251],
    },
    {
        283,
        0,
        0,
        "Red beard 2",
        "Sanjuro",
        4,
        6,
        "\0"
        "It's a movie that celebrates\0"
        "human spirit.\0"
        "\0"
        "It's a bit long, but the ending's\0"
        "a real tear jerker.\0",
    },
    {
        284,
        0,
        0,
        "To meet or not",
        "Sanjuro",
        4,
        12,
        "\0"
        "To my dear friend, #0.\0"
#if GAME >= 2
        "It is said that samurai no longer\0"
        "exist in Japan, but I believe\0"
        "you are what they define as a\0"
        "true samurai...\0"
#else
        "It is said that samurai no loner\0"
        "exist in Japan, but I believe\0"
        "you are what they define a true\0"
        "samurai...\0"
#endif
        "\0"
        "I shall visit Japan next year.\0"
        "Do you want to meet up? I'd\0"
        "like to talk to you.\0"
        "\0"
        "Your friend in South Dakota.\0",
    },
    {
        285,
        1,
        0,
        "No subject",
        "Gardenia",
        13,
        3,
        "\0"
        "#0, you like flowers?\0"
        "\0",
        ReMail[252],
        ReMail[253],
    },
    {
        286,
        1,
        0,
        "RE: Yeah",
        "Gardenia",
        13,
        12,
        "\0"
        ">I like them.\0"
        "\0"
        "I see.\0"
        "\0"
        "I went to see the flower fields,\0"
        "but they've become greenhouses.\0"
        "The flowers were all so beautiful,\0"
        "but seemed to be suffocating...\0"
        "It was a sad sight to see.\0"
        "\0"
        "\0",
        ReMail[254],
        ReMail[255],
    },
    {
        287,
        1,
        0,
        "RE: I see",
        "Gardenia",
        13,
        9,
        "\0"
        ">That's kind of sad.\0"
        "\0"
        "Those flowers won't live outside\0"
        "the greenhouse. How ironic...\0"
        "\0"
        "A hymn of the fields...\0"
        "\0"
        "\0",
        ReMail[256],
        ReMail[257],
    },
    {
        288,
        0,
        0,
        "RE: I get it",
        "Gardenia",
        13,
        12,
        "\0"
        ">Do the names of the areas you take\0"
        ">me to have flower names because you\0"
        ">like flowers?\0"
        "\0"
        "Yes, that's basically why. BTW, I'm\0"
        "the silent type and usually don't\0"
        "have much to say, but it's strange...\0"
        "For some reason, I seem to talk a lot\0"
        "more when you are around.\0"
        "\0"
        "\0",
    },
    {
        289,
        0,
        0,
        "No subject",
        "Gardenia",
        13,
        3,
        "\0"
        "I wish to see you.\0"
        "\0",
    },
    {
        290,
        1,
        0,
        "Flexed Arm Hang",
        "Natsume",
        11,
        6,
        "\0"
        "I was supposed to be doing some\0"
        "arm hangs in gym, but I forgot to\0"
        "hang on and I fell... It was so\0"
        "embarassing...\0"
        "\0",
        ReMail[258],
        ReMail[259],
    },
    {
        291,
        1,
        0,
        "RE: Beforehand",
        "Natsume",
        11,
        14,
        "\0"
        ">You're pretty clumsy. :-) Just\0"
        ">take a deep breath before you\0"
        ">hold the bar.\0"
        "\0"
        "I see... well now, I feel like\0"
        "I'll be able to hang on next\0"
        "time. I actually suck at sports.\0"
        "I can rationalize in my head,\0"
        "but my body just won't follow.\0"
        "The day before track & field\0"
        "day, I'd always get sick...\0"
        "\0"
        "I'm so bad... :(\0",
        ReMail[260],
        ReMail[261],
    },
    {
        292,
        1,
        0,
        "RE: Good",
        "Natsume",
        11,
        6,
        "\0"
        ">Everyone's good at different\0"
        ">things so you shouldn't worry\0"
        ">too much.\0"
        "\0"
        "Any advice?\0",
        ReMail[262],
        ReMail[263],
    },
    {
        293,
        0,
        0,
        "RE: Flexed Arm Hang",
        "Natsume",
        11,
        12,
        "\0"
        ">Grip the bar tight and take a\0"
        ">deep breath. I'm sure you can\0"
        ">do it. Just don't give up.\0"
        "\0"
        "Dear #0,\0"
        "\0"
        "You are so sweet. I... I think\0"
        "you're the best.\0"
        "\0"
        "Thank you so much. I'll definitely\0"
        "be able to do it now.\0",
    },
    {
        294,
        0,
        0,
        "Mission accomplished!",
        "Natsume",
        11,
        10,
        "\0"
        "I can finally do the arm hang.\0"
        "I didn't know if I should send\0"
        "out an email, but I decided that\0"
        "I would, especially since I was\0"
        "able to do them because of you.\0"
        "\0"
        "#0.\0"
        "I think I'm in love with you!\0"
        "\0",
    },
    {
        295,
        1,
        0,
        "The pup",
        "Moonstone",
        7,
        2,
        "\0"
        "...\0",
        ReMail[264],
        ReMail[265],
    },
    {
        296,
        1,
        0,
        "RE: What is it?",
        "Moonstone",
        7,
        9,
        "\0"
        ">Did something happen to the puppy?\0"
        "\0"
        "It's sprinkling.\0"
        "I took a jog in the park.\0"
        "Didn't see the pup today.\0"
        "Wonder where he is...\0"
        "\0"
        "\0",
        ReMail[266],
        ReMail[267],
    },
    {
        297,
        1,
        0,
        "RE: Raining",
        "Moonstone",
        7,
        9,
        "\0"
        ">It's raining so it must be taking\0"
        ">shelter somewhere, but yeah, I'm\0"
        ">worried too.\0"
        "\0"
        "Maybe the fish sausage wasn't a\0"
        "good idea... I tried it, but it\0"
        "didn't do anything to me.\0"
        "\0",
        ReMail[268],
        ReMail[269],
    },
    {
        298,
        0,
        0,
        "RE: Don't worry",
        "Moonstone",
        7,
        7,
        "\0"
        ">Tomorrow, I'm sure it'll come out\0"
        ">to see you.\0"
        "\0"
        "I hope so.\0"
        "\0"
        "\0",
    },
    {
        299,
        0,
        0,
        "Relief",
        "Moonstone",
        7,
        8,
        "\0"
        "The pup enjoyed his walk with the\0"
        "old man who lives next door. When\0"
        "the pup noticed me, he tried to\0"
        "chase me and upset the old man.\0"
        "I'm changing my jogging route.\0"
        "I can visit the pup anytime.\0"
        "\0",
    },
    {
        300,
        1,
        0,
        "Weirdness",
        "Marlo",
        3,
        5,
        "\0"
        "The infection is continuing,\0"
        "but the servers are opening up.\0"
        "Don't you think it's weird?\0"
        "\0",
        ReMail[270],
        ReMail[271],
    },
    {
        301,
        1,
        0,
        "RE: That's true",
        "Marlo",
        3,
        9,
        "\0"
        ">But I'm just trying to do the\0"
        ">best I can from the options\0"
        ">that I have.\0"
        "\0"
        "Still the optimistic fella...\0"
        "A bit moody... but it ain't bad.\0"
        "\0"
        "\0",
        ReMail[272],
        ReMail[273],
    },
    {
        302,
        1,
        0,
        "RE: I know.",
        "Marlo",
        3,
        11,
        "\0"
        ">I can tell by looking at you.\0"
        ">Or else, I wouldn't ask you to\0"
        ">come along.\0"
        "\0"
        "Hey, I ain't the type of person\0"
        "you think I am.\0"
        "\0"
#if GAME >= 2
        "And I hate being labeled by\0"
#else
        "And I hate being labled by\0"
#endif
        "someone who thinks they know\0"
        "everything about me.\0",
        ReMail[274],
        ReMail[275],
    },
    {
        303,
        0,
        0,
        "RE: Sorry",
        "Marlo",
        3,
        15,
        "\0"
        ">I didn't mean it like that.\0"
        "\0"
        "Hey, you're throwing me off.\0"
        "That's OK. Don't worry about it.\0"
        "I just wanted to mess with ya.\0"
        "See, I'm a bit twisted... Anyway,\0"
        "don't ever forget to have a pure\0"
        "heart. I've never been one to\0"
        "become attached to anyone; I just\0"
        "don't like all that fake stuff.\0"
        "So just be honest with me, OK?\0"
        "It just makes everything easier\0"
        "and more comfortable.\0"
        "\0",
    },
    {
        304,
        0,
        0,
        "Hey",
        "Marlo",
        3,
        9,
        "\0"
        "Your friend's conscious, right?\0"
        "\0"
        "Glad to hear it.\0"
        "\0"
        "Your efforts weren't wasted.\0"
        "Congratulations. May be I should\0"
        "put in more effort.\0"
        "\0",
    },
    {
        305,
        1,
        0,
        "Savings",
        "Rachel",
        12,
        13,
        "\0"
        "I've always been the type who\0"
        "can't continue anything for long,\0"
        "but there's just one thing I've\0"
        "managed to continue. And that's\0"
        "saving money. Savings is the way\0"
        "to go, man. You'll only keep\0"
        "using money if you don't put it\0"
        "away. Leave it in a bank and it'll\0"
        "grow. May not be much, but it's a\0"
        "start.\0"
        "\0"
        "Well, I'm off to check my balance.\0",
        ReMail[276],
        ReMail[277],
    },
#if GAME >= 2
    {
        306,
        1,
        0,
        "RE:B-day Money",
        "Rachel",
        12,
        9,
        "\0"
        ">I save up the money I get from my\0"
        ">grandparents for birthday. I\0"
        ">wonder how much I have...\0"
        "\0"
        "No way! You're not asking them to\0"
        "manage it are you?\0"
        "\0"
        "\0",
        ReMail[278],
        ReMail[279],
    },
#else
    {
        306,
        1,
        0,
        "RE:B-day Money,",
        "Rachel",
        12,
        9,
        "\0"
        ">I save up the money I get from my\0"
        ">grandparents for birthday. I\0"
        ">wonder how much I have...\0"
        "\0"
        "No way! You're not asking them to\0"
        "manage it are you?\0"
        "\0"
        "\0",
        ReMail[278],
        ReMail[279],
    },
#endif
    {
        307,
        1,
        0,
        "RE: No Problem",
        "Rachel",
        12,
        27,
        "\0"
        ">I bought a bike the other day with\0"
        ">the money I saved.\0"
        "\0"
        "Kids use money if they have it.\0"
        "But me, I was different. If I\0"
        "asked my parents for a bike,\0"
        "they just drew out my money and\0"
        "bought it...\0"
        "And this one time, they asked me\0"
        "to run some errands, but I was\0"
        "tired so I refused. Well, they\0"
        "said they bought me a bike so\0"
        "that was the least I could do. I\0"
        "was so pissed, I told em it was\0"
        "my money, so leave me alone.\0"
        "Guess what they came back with?!\0"
        "They had the nerve to say that\0"
        "it wasn't all my money they used\0"
        "and that they would take back\0"
        "the amount my mom pitched in.\0"
        "So they took off one wheel and\0"
        "made it into a unicycle... Well,\0"
        "needless to say I became a\0"
        "wheelie expert.\0"
        "\0"
#if GAME >= 2
        "This is all true, by the way...\0",
#else
        "This is all true, by the way..\0",
#endif
        ReMail[280],
        ReMail[281],
    },
    {
        308,
        0,
        0,
        "RE: Heh heh",
        "Rachel",
        12,
        20,
        "\0"
        ">That's pretty funny.\0"
        "\0"
        "No, it ain't funny! You don't\0"
        "understand. But ya know, the\0"
        "first time I started saving\0"
        "money was when my old man gave\0"
        "me a piggy bank. I was gonna\0"
        "fill up that thing to buy some\0"
        "make up, but I just couldn't\0"
        "break it... it's still in my\0"
        "room. I never bought the make\0"
#if GAME >= 2
        "up, but every time I see that\0"
#else
        "up, but everytime I see that\0"
#endif
        "pig, it reminds me of my old\0"
        "man. It's not just full of\0"
        "money, but of memories as\0"
        "well. Oh, hey, don't get me\0"
        "wrong. My dad's still in\0"
        "great condition. He's not\0"
        "dead yet.\0",
    },
    {
        309,
        0,
        0,
        "Next time",
        "Rachel",
        12,
        6,
        "\0"
        "E-mail's so tedious. Wanna get\0"
        "together sometime? I mean as\0"
        "business partners... well for\0"
        "now, at least... \0"
        "\0",
    },
    {
        310,
        1,
        0,
        "Canned Foods",
        "Nuke Usagimaru",
        5,
        4,
        "\0"
        "Checked out the canned food\0"
        "section. There's so many of 'em!\0"
        "\0",
        ReMail[282],
        ReMail[283],
    },
    {
        311,
        1,
        0,
        "RE: Yeah",
        "Nuke Usagimaru",
        5,
        9,
        "\0"
        ">It's hard to pick the one you\0"
        ">want.\0"
        "\0"
        "The packaging is awesome, too.\0"
        "With all those pictures on the\0"
        "labels, you can immediately\0"
        "tell what's inside.\0"
        "\0",
        ReMail[284],
        ReMail[285],
    },
    {
        312,
        1,
        0,
        "RE: You're right",
        "Nuke Usagimaru",
        5,
        12,
        "\0"
        ">Canned peaches, canned oranges...\0"
        "\0"
        "Corned beef... There's even yakitori\0"
        "too. But what surprised me the most\0"
        "was canned cat! I dunno if they\0"
#if GAME >= 2
        "taste different depending on their\0"
        "breed, but there was a large stock of\0"
#else
        "taste different depending on their0breed, but there was a large stoc"
        "k of\0"
#endif
        "Maine Coon cans...\0"
        "\0"
        "\0"
        "\0",
        ReMail[286],
        ReMail[287],
    },
    {
        313,
        0,
        0,
        "RE: Uh...",
        "Nuke Usagimaru",
        5,
        13,
        "\0"
        ">...that's cat food...\0"
        "\0"
        "Forgive me...\0"
        "\0"
        "Now I am impressed!\0"
        "#0!\0"
        "PLEASE be my partner! I mean\0"
        "I already have one, but she'd\0"
        "rather be an editor than a\0"
        "stand up comic.\0"
        "\0"
        "\0",
    },
    {
        314,
        0,
        0,
        "Drop by",
        "Nuke Usagimaru",
        5,
        6,
        "\0"
        "I'll be performing live in Shinjyuku\0"
        "so drop on by if you're free.\0"
        "You're guaranteed some laughs.\0"
        "Well, I hope you'll find it funny.\0"
        "\0",
    },
    {
        315,
        1,
        0,
        "I'm sure you know",
        "Terajima Ryoko",
        14,
        16,
        "\0"
        "We only recently got a PC. In this\0"
        "age where each person has their\0"
        "own PC, we are way behind... We\0"
        "also like to cook rice. My father\0"
        "is a rice freak and he's so\0"
        "stubborn when it comes to rice. He\0"
        "likes it firm. Last time when the\0"
        "rice was cooked on the soft side,\0"
        "he yelled, \"Become one with the\0"
        "rice! Understand its feelings!\" to\0"
        "the cook on duty.\0"
        "\0"
        "My father just loves rice to death.\0"
        "But he's a bit too sensitive.\0"
        "\0",
        ReMail[288],
        ReMail[289],
    },
    {
        316,
        1,
        0,
        "RE: Not bit",
        "Terajima Ryoko",
        14,
        17,
        "\0"
        ">I think he is pretty neurotic...\0"
        ">Feelings of rice...\0"
        "\0"
        "But he can be funny. During the\0"
        "school festival, there was a\0"
        "young man who asked me out. While\0"
        "we were having coffee, some men\0"
        "dressed from head to toe in black\0"
        "whisked the young man away. When\0"
        "When I told my father that, he\0"
        "said, \"Surprised ya, huh?\"\0"
        "like he was proud. :)\0"
        "\0"
        "Now how funny is that?\0"
        "He can be pretty sneaky.\0"
        "\0",
        ReMail[290],
        ReMail[291],
    },
    {
        317,
        1,
        0,
        "RE: Funny?",
        "Terajima Ryoko",
        14,
        10,
        "\0"
        ">I wonder what happened to that\0"
        ">poor guy...\0"
        "\0"
        "Isn't it hilarious? I'm a\0"
        "little weird compared to\0"
        "other people, you know.\0"
        "Sorry if I'm wrong...\0"
        "How embarrassing.\0"
        "\0",
        ReMail[292],
        ReMail[293],
    },
    {
        318,
        0,
        0,
        "RE: Don't worry",
        "Terajima Ryoko",
        14,
        13,
        "\0"
        ">You're little off, but it's very\0"
        ">Ryoko-ish, so just stay the way\0"
        ">you are.\0"
        "\0"
        "Yes, my friends tell me that as well.\0"
        "They say I'm strange, but funny. :)\0"
        "But that's the first time someone\0"
        "other than my father said anything\0"
        "like that to me.\0"
        "\0"
        "Thank you.\0"
        "\0",
    },
    {
        319,
        0,
        0,
        "#0!",
        "Terajima Ryoko",
        14,
        12,
        "\0"
        "Will you meet my father next time?\0"
        "\0"
        "When I told my father about you,\0"
        "#0, I think he was\0"
        "surprised. He said,\"...just bring\0"
#if GAME >= 2
        "him over.\" I think he's embarrassed.\0"
#else
        "him over\". I think he's embarrassed.\0"
#endif
        "I think it's kinda cute that he\0"
        "reacts this way. But...\0"
        "\0"
        "I don't see why he'd be embarrassed.\0"
        "\0",
    },
    {
        320,
        0,
        0,
        "Version Update",
        "CC Corporation",
        23,
        27,
        "\0"
        "The system of \"The World\" has been\0"
        "updated to #YVer. 2.75#W. With this\0"
#if GAME >= 2
        "update, the following features\0"
#else
        "update, the following elements\0"
#endif
        "have been added:\0"
        "\0"
        "Monster Tolerances:\0"
        "For a group of monsters, certain\0"
        "physical / magical attacks will\0"
        "cause zero damage because of their\0"
        "defense mechanisms.\0"
        "\0"
        "Elemental Hit:\0"
        "Attack with Elemental Skills that\0"
        "are opposite the monster attribute\0"
        "and it will result in double (2x) the\0"
        "damage.\0"
        "\0"
        "Treasure Chest Items:\0"
        "You may obtain different items\0"
        "depending on the type of treasure\0"
        "chests. Many items are now\0"
        "available from the Gott statue.\0"
        "\0"
        "For more details, please see the\0"
        "Version Update Information listed\0"
        "on the BOARD.\0",
    },
    {
        321,
        0,
        0,
        "Tetrapod",
        "BlackRose",
        15,
        4,
        "\0"
        "You read Wiseman's mail, right?\0"
        "You'd better take me along on\0"
        "your next mission!\0",
    },
    {
        322,
        0,
        0,
        "Have a favor",
        "Terajima Ryoko",
        14,
        10,
        "\0"
        "A while ago, I heard that\0"
        "there is a very rare item at\0"
        "#B\x83\xb0 Generous Bemused Virgin#W.\0"
        "\0"
        "But I feel I'd get lost if I\0"
        "go alone... If you don't mind,\0"
        "may I ask you to guide me\0"
        "to the location?\0"
        "\0",
    },
#if GAME >= 2
    {
        323,
        0,
        0,
        "Version Update",
        "CC Corporation",
        23,
        15,
        "\0"
        "The system of \"The World\" has been\0"
        "updated to #YVer. 3.02#W. With this\0"
        "update, the following feature has been\0"
        "added:\0"
        "\0"
        "Grunty Search:\0"
        "Grunties that have been raised can now\0"
        "search for objects in the field.\0"
        "\0"
        "For more details, please see the\0"
        "Version Update Information listed\0"
        "on the BOARD.\0"
        "\0"
        "\0",
    },
    {
        324,
        0,
        0,
        "From the Grunty Ranch",
        "CC Corporation",
        23,
        10,
        "\0"
        "In the towns where you've raised every\0"
        "type of Grunty, you can now enter them\0"
        "in a #YFlag Race#W.\0"
        "\0"
        "You can register at the #YGrunty Ranch#W,\0"
        "so aim to become the fastest Grunty racer\0"
        "in \"The World!\"\0"
        "\0"
        "\0",
    },
    {
        325,
        0,
        0,
        "Please Help",
        "Terajima Ryoko",
        14,
        9,
        "\0"
        "I heard that there is a very\0"
        "rare item at:\0"
        "#B\x83\xb6 Raging Facing Mirrors Virgin#W.\0"
        "\0"
        "I promise not to be a nuisance.\0"
        "Would you mind accompanying me\0"
        "for the second time?\0"
        "\0",
    },
    {
        326,
        0,
        0,
        "I'm off",
        "BlackRose",
        15,
        8,
        "\0"
        "Looks like there's a cool item at:\0"
        "#B\x83\xb6 Raging Facing Mirrors Virgin#W.\0"
        "Wanna check it out?\0"
        "\0"
        "Lotta things can happen, so don't\0"
        "you wanna get the good items\0"
        "and be prepared?\0",
    },
    {
        327,
        0,
        0,
        "Rebirth",
        "Aura",
        20,
        17,
        "\0"
        "This is my birthplace.\0"
        "\0"
        "This is where my mother was born.\0"
        "And now, another life is about\0"
        "to be born.\0"
        "\0"
        "But at the same time, there is \0"
        "something that wishes to prevent\0"
        "its birth.\0"
        "\0"
        "Only you...\0"
        "\0"
        "Only you will be able to\0"
        "stop the same mistake.\0"
        "\0"
        "#B\x83\xb6 Hidden Beginning Holy Ground#W\0",
    },
    {
        328,
        0,
        0,
        "Item Completion",
        "CC Corporation",
        23,
        13,
        "\0"
        "Thank you for waiting! This is\0"
        "information regarding the event hosted\0"
        "by CC Corporation.\0"
        "\0"
        "The #YItem Completion#W event that was\0"
        "cancelled due to system problems, have\0"
        "now resumed.\0"
        "\0"
        "For more details, please see the\0"
        "Version Update Information listed\0"
        "on the BOARD.\0"
        "\0",
    },
    {
        329,
        0,
        0,
        "Bearer of the Bracelet",
        "Helba",
        17,
        27,
        "\0"
        "That bracelet is indeed appropriate\0"
        "for you.\0"
        "\0"
        "If you desire to see what the new\0"
        "order has brought to this world, then\0"
        "I will lend you a hand as well.\0"
        "\0"
        "Also, I will inform you that strange\0"
        "players have drifted into Net Slum.\0"
        "\0"
        "They are:\0"
        "Tsukasa\0"
        "Subaru\0"
        "Sora\0"
        "\0"
        "The three of them are... No. You,\0"
        "yourself should find out the truth\0"
        "about them.\0"
        "\0"
        "I am including mine and their member\0"
        "addresses.\0"
        "\0"
        "If you like, use them.\0"
        "\0"
        "\0"
        "\0",
    },
    {
        330,
        1,
        0,
        "About the Past",
        "Helba",
        17,
        8,
        "\0"
        "All had begun before you started\0"
        "playing.\0"
        "\0"
        "Maybe you should know the story that\0"
        "happened in \"The World\" in the past.\0"
        "\0"
        "#R\0",
        ReMail[294],
        ReMail[295],
    },
    {
        331,
        1,
        0,
        "RE: I want to know",
        "Helba",
        17,
        11,
        "\0"
        ">Please tell me.\0"
        "\0"
        "Before you came here, a Wavemaster\0"
        "named Tsukasa appeared in this world.\0"
        "\0"
        "Although Tsukasa was a regular player,\0"
        "he was was forbidden to log out by\0"
        "Morganna.\0"
        "\0"
        "#R\0",
        ReMail[296],
        ReMail[297],
    },
    {
        332,
        1,
        0,
        "RE: Why?",
        "Helba",
        17,
        12,
        "\0"
        ">Why did Morganna do that to\0"
        ">Tsukasa?\0"
        "\0"
        "She wanted to hold on to Tsukasa as a\0"
        "factor that formed Aura.\0"
        "\0"
        "The negative soul that Tsukasa\0"
        "possessed was necessary as an element\0"
        "for the Aura that Morganna desired.\0"
        "\0"
        "#R\0",
        ReMail[298],
        ReMail[299],
    },
    {
        333,
        1,
        0,
        "RE: So?",
        "Helba",
        17,
        11,
        "\0"
        ">So what happened to Tsukasa? Was\0"
        ">he able to log out?\0"
        "\0"
        "\0"
        "Tsukasa broke Morganna's binds and\0"
        "gave birth to Aura. However, it was\0"
        "the pure existence that Morganna did\0"
        "not desire.\0"
        "\0"
        "And then... Tsukasa returned.#R\0",
        ReMail[300],
        ReMail[301],
    },
    {
        334,
        1,
        0,
        "RE: May be...",
        "Helba",
        17,
        16,
        "\0"
        ">The Tsukasa in \"The World\" right\0"
        ">now isn't the Tsukasa that logged\0"
        ">out...? Is he even a player?\0"
        "\0"
        "Keen insight.\0"
        "\0"
        "The current Tsukasa, Subaru, and Sora\0"
        "may be a wandering AI created by\0"
        "the player's memory in a trashed\0"
        "character data.\0"
        "\0"
        "But like I said. It is your job to\0"
        "find out the truth.\0"
        "\0"
        "#R\0",
        ReMail[302],
        ReMail[303],
    },
    {
        335,
        0,
        0,
        "RE: The World",
        "Helba",
        17,
        19,
        "\0"
        ">What's going to happen to it now?\0"
        "\0"
        "More time is needed to see and\0"
        "see and understand what the death and\0"
        "birth of Aura has brought on to this\0"
        "world.\0"
        "\0"
        "However... I believe that your actions\0"
        "had made this world into a better\0"
        "place.\0"
        "\0"
        "- or is that very unlike me?\0"
        "\0"
        "\0"
        "\0"
        "\0"
        "\0"
        "#R\0",
    },
    {
        336,
        1,
        0,
        "Why?",
        "Tsukasa",
        27,
        5,
        "\0"
        "Why do you try to involve me? I just\0"
        "want to be somewhere quiet alone, so\0"
        "that no one can bother me...\0"
        "\0",
        ReMail[304],
        ReMail[305],
    },
    {
        337,
        1,
        0,
        "RE: Because...",
        "Tsukasa",
        27,
        13,
        "\0"
        ">I want to know more about you... and\0"
        ">because I want to.\0"
        "\0"
        "Huh...? I think... I think someone\0"
        "said that to me before...\0"
        "\0"
        "My memories are full of holes, and\0"
        "very ambiguous.\0"
        "\0"
        "\0"
        "\0"
        "\0",
        ReMail[306],
        ReMail[307],
    },
    {
        338,
        1,
        0,
        "RE: Um...",
        "Tsukasa",
        27,
        13,
        "\0"
        ">Can't you remember anything? Like\0"
        ">about people you know and stuff...?\0"
        "\0"
        "People... I think there were people I\0"
        "knew...\0"
        "\0"
        "Mimiru... Bear... BT... Crim... Sora...\0"
        "and Subaru...\0"
        "\0"
        "And there was a girl that was asleep...\0"
        "\0"
        "\0",
        ReMail[308],
        ReMail[309],
    },
    {
        339,
        1,
        0,
        "RE: Girl",
        "Tsukasa",
        27,
        14,
        "\0"
        ">You mean Aura?\0"
        "\0"
        "That might have been her name...\0"
        "\0"
        "She was floating on top of the bed\0"
        "and was asleep. I couldn't talk to\0"
        "her, but she was important to me.\0"
        "\0"
        "And then, I thought to wake her up...\0"
        "I wonder what happened to her...?\0"
        "\0"
        "\0"
        "\0",
        ReMail[310],
        ReMail[311],
    },
    {
        340,
        1,
        0,
        "RE: She awakened!",
        "Tsukasa",
        27,
        9,
        "\0"
        ">Aura awakened!\0"
        "\0"
        "She opened her eyes in front of me\0"
        "and smiled.\0"
        "\0"
        "...I remember now... I was the one\0"
        "who awakened Aura...\0"
        "\0",
        ReMail[312],
        ReMail[313],
    },
    {
        341,
        0,
        0,
        "RE: Thanks",
        "Tsukasa",
        27,
        15,
        "\0"
        ">Then I better thank you!\0"
        ">\0"
        ">This world was saved because you\0"
        ">awakened Aura!\0"
        "\0"
        "Don't thank me because... I was the\0"
        "one that was saved the most.\0"
        "\0"
        "Yeah. I was able to find a place for\0"
        "myself.\0"
        "\0"
        "\0"
        "\0"
        "\0",
    },
    {
        342,
        1,
        0,
        "Please Tell Me",
        "Subaru",
        28,
        9,
        "\0"
        "When I was consicous, I was walking\0"
        "in Net Slum.\0"
        "\0"
        "My memories are very fragmented.\0"
        "\0"
        "Who am I?\0"
        "\0"
        "\0",
        ReMail[314],
        ReMail[315],
    },
    {
        343,
        1,
        0,
        "RE: Don't worry",
        "Subaru",
        28,
        12,
        "\0"
        ">Just take it slowly. There's no rush\0"
        ">to remember things.\0"
        "\0"
        "Thank you for your feelings. But why\0"
        "is not being able to remember this\0"
        "anxious?\0"
        "\0"
        "The only thing I remember is the name\0"
        "of Subaru of the Crimson Knights.\0"
        "\0"
        "\0",
        ReMail[316],
        ReMail[317],
    },
    {
        344,
        1,
        0,
        "RE: Crimson Knights",
        "Subaru",
        28,
        11,
        "\0"
        ">Is it the name of the team that you\0"
        ">were a part of?\0"
        "\0"
        "Yes, I think I was in the position to\0"
        "lead them.\0"
        "\0"
        "But every time I think of the name, I\0"
        "feel pain...\0"
        "\0"
        "\0",
        ReMail[318],
        ReMail[319],
    },
    {
        345,
        1,
        0,
        "RE: For you",
        "Subaru",
        28,
        13,
        "\0"
        ">Was the Crimson Knights a burden?\0"
        "\0"
        "Maybe... it was... I may have lost\0"
        "myself by being imprisoned by the\0"
        "position of \"Subaru of the Crimson\0"
        "Knights.\"\0"
        "\0"
        "Is my powerlessness the reason why\0"
        "there is no longer the Crimson Knights\0"
        "in the current \"The World\"?\0"
        "\0"
        "\0",
        ReMail[320],
        ReMail[321],
    },
    {
        346,
        1,
        0,
        "RE: You shouldn't",
        "Subaru",
        28,
        17,
        "\0"
        ">Don't think that everything is\0"
        ">because of you. I was scolded for\0"
        ">that too, like \"What the hell am I\0"
        ">supposed to do, if you're like that?!\"\0"
        ">:-)\0"
        "\0"
        "You have very good friends.\0"
        "\0"
        "I remember now that I had met great\0"
        "people in \"The World.\"\0"
        "\0"
        "I was saved by the various encounters\0"
        "with other people.\0"
        "\0"
        "\0"
        "\0",
        ReMail[322],
        ReMail[323],
    },
    {
        347,
        0,
        0,
        "RE: Important Thing",
        "Subaru",
        28,
        21,
        "\0"
        ">What is it that you want to do the\0"
        ">most now? If you know what that is,\0"
        ">then you don't need to be worried.\0"
        "\0"
        "I just wish to be free.\0"
        "\0"
        "I think I can find what is important\0"
        "by being true to myself and not be\0"
        "bound to anything.\0"
        "\0"
        "But... may be I have already found\0"
        "it...\0"
        "\0"
        "Thank you for letting me remeber\0"
        "something very important to me.\0"
        "\0"
        "\0"
        "\0"
        "\0"
        "\0",
    },
    {
        348,
        1,
        0,
        "Friends",
        "Sora",
        29,
        6,
        "\0"
        "Boing!\0"
        "\0"
        "Your character is interesting! Let's\0"
        "be friends!\0"
        "\0",
        ReMail[324],
        ReMail[325],
    },
    {
        349,
        1,
        0,
        "RE: Huh?",
        "Sora",
        29,
        8,
        "\0"
        ">What do you like about me?\0"
        "\0"
        "You know! The bracelet! That's the\0"
        "proof of a baaaaaaaaaaaad player!\0"
        "\0"
        "I'm soooo jealous!\0"
        "\0",
        ReMail[326],
        ReMail[327],
    },
    {
        350,
        1,
        0,
        "You knew?",
        "Sora",
        29,
        12,
        "\0"
        ">I forgot to explain it...\0"
        "\0"
        "Don't play with me!\0"
        "\0"
        "Of course I knew! I'm not like that\0"
        "stupid Heavy Axeman.\0"
        "\0"
        "Anyway, tell me who you got that\0"
        "bracelet from!\0"
        "\0"
        "\0",
        ReMail[328],
        ReMail[329],
    },
    {
        351,
        1,
        0,
        "RE: Aura",
        "Sora",
        29,
        9,
        "\0"
        ">I got it from a girl name Aura.\0"
        "\0"
        "Man, you got no survival skills!\0"
        "\0"
        "Are you just honest, or are you just\0"
        "an idiot?\0"
        "\0"
        "\0",
        ReMail[330],
        ReMail[331],
    },
    {
        352,
        1,
        0,
        "RE: Idiot",
        "Sora",
        29,
        11,
        "\0"
        ">Yeah, I might be. People say that I\0"
        ">miss the point a lot. :-)\0"
        "\0"
        "I guess it's fine. Better to be an\0"
        "interesting idiot than a boring\0"
        "honest guy.\0"
        "\0"
        "Hey, will you give me that bracelet?\0"
        "\0"
        "\0",
        ReMail[332],
        ReMail[333],
    },
    {
        353,
        0,
        0,
        "RE: Sorry...",
        "Sora",
        29,
        15,
        "\0"
        ">I can't give this to someone else.\0"
        "\0"
        "I'm just kidding.\0"
        "\0"
        "After that old lady Morgana punished\0"
        "me, I don't want to do those things\0"
        "anymore!\0"
        "\0"
        "But I'm a bit interested in how you\0"
        "are going to use that bracelet.\0"
        "\0"
        "\0"
        "\0"
        "\0",
    },
    {
        354,
        1,
        0,
        "Past",
        "Mia",
        1,
        6,
        "\0"
        "I met you for the first time in the\0"
        "dungeon, but I feel as though I've\0"
        "known you for a long time....\0"
        "\0"
        "\0",
        ReMail[334],
        ReMail[335],
    },
    {
        355,
        1,
        0,
        "RE: So",
        "Mia",
        1,
        11,
        "\0"
        ">Did you remember something?\0"
        "\0"
        "It's still vague, but I remembered\0"
        "seeing you in Mac Anu.\0"
        "\0"
        "When I first saw your bracelet, I\0"
        "knew that someone who would change my\0"
        "fate has appeared.\0"
        "\0"
        "\0",
        ReMail[336],
        ReMail[337],
    },
    {
        356,
        1,
        0,
        "RE: Fate",
        "Mia",
        1,
        9,
        "\0"
        ">Was I able to change your fate in a\0"
        ">good direction?\0"
        "\0"
        "There's not standards like good or bad\0"
        "in fate. It's just whether or not that\0"
        "person enjoys that fate.\0"
        "\0"
        "\0",
        ReMail[338],
        ReMail[339],
    },
    {
        357,
        1,
        0,
        "RE: Then...",
        "Mia",
        1,
        12,
        "\0"
        ">Are you enjoying your current life?\0"
        "\0"
        "I guess... Elk comes every day and\0"
        "takes me to different places, so I'm\0"
        "not bored.\0"
        "\0"
        "Oh, I get it... maybe little things\0"
        "like that is what enjoying is about?\0"
        "\0"
        "\0"
        "\0",
        ReMail[340],
        ReMail[341],
    },
    {
        358,
        1,
        0,
        "RE: You two",
        "Mia",
        1,
        10,
        "\0"
        ">You guys really like each other, don't\0"
        ">you?\0"
        "\0"
        "Yeah, ever since the first time I met\0"
        "Elk, it didn't feel like we were two\0"
        "different people. It felt really\0"
        "nostalgic, like we've known each\0"
        "other before.\0"
        "\0",
        ReMail[342],
        ReMail[343],
    },
    {
        359,
        0,
        0,
        "RE: You",
        "Mia",
        1,
        19,
        "\0"
        ">I think you have changed.\0"
        ">\0"
        ">Before, you never talked about other\0"
        ">people.\0"
        "\0"
        "\0"
        "Probably there was nothing of true\0"
        "interest to me in the past.\0"
        "\0"
        "But it's different now.\0"
        "\0"
        "I want to know a lot more about\0"
        "myself, Elk, and you.\0"
        "\0"
        "Invite me again!\0"
        "\0"
        "\0"
        "\0",
    },
    {
        360,
        1,
        0,
        "I'm sorry",
        "Elk",
        10,
        5,
        "\0"
        "I've just kept you worried all the\0"
        "time. I'm really sorry.\0"
        "\0"
        "\0",
        ReMail[344],
        ReMail[345],
    },
    {
        361,
        1,
        0,
        "RE: Don't Apologize",
        "Elk",
        10,
        10,
        "\0"
        ">We're friends, so it's fine. Don't\0"
        ">be sorry. :-)\0"
        "\0"
        "I've never had any friends, so I\0"
        "don't know what to say...\0"
        "\0"
        "\0"
        "\0"
        "\0",
        ReMail[346],
        ReMail[347],
    },
    {
        362,
        1,
        0,
        "RE: Mia",
        "Elk",
        10,
        7,
        "\0"
        ">I'm not the only one. Mia is your\0"
        ">friend too, right?\0"
        "\0"
        "Mia... is more of my ideal self then\0"
        "a friend...\0"
        "\0",
        ReMail[348],
        ReMail[349],
    },
    {
        363,
        1,
        0,
        "RE: You",
        "Elk",
        10,
        18,
        "\0"
        ">Did you want to be like Mia?\0"
        "\0"
        "I'm not very good at telling people\0"
        "how I feel...\0"
        "\0"
        "And I always worried about how other\0"
        "people perceived me...\0"
        "\0"
        "I didn't like that, and wanted to\0"
        "change and came to \"The World,\" but\0"
        "I was unable to change.\0"
        "\0"
        "That's why Mia is my ideal self that\0"
        "I wanted to become, but couldn't.\0"
        "\0"
        "\0"
        "\0",
        ReMail[350],
        ReMail[351],
    },
    {
        364,
        1,
        0,
        "RE: No Reason",
        "Elk",
        10,
        10,
        "\0"
        ">There's no longer a reason to pursue\0"
        ">your ideals any more.\0"
        ">\0"
        ">You've changed from the old Elk.\0"
        "\0"
        "Really...? Was I able to change?\0"
        "\0"
        "\0"
        "\0",
        ReMail[352],
        ReMail[353],
    },
    {
        365,
        0,
        0,
        "RE: You've Changed",
        "Elk",
        10,
        13,
        "\0"
        ">You said that you didn't know how to\0"
        ">express yourself, but I understood\0"
        ">your feelings.\0"
        ">\0"
        ">And you were the one that sacrificed\0"
        ">yourself to protect me!\0"
        "\0"
        "Thanks! I'll try to believe in myself\0"
        "again!\0"
        "\0"
        "In both the net and the real world!\0"
        "\0",
    },
    {
        366,
        1,
        0,
        "Hey",
        "Yasuhiko",
        2,
        5,
        "\0"
        "How are things? I think I've got\0"
        "my instincts back.\0"
        "\0"
        "\0",
        ReMail[354],
        ReMail[355],
    },
    {
        367,
        1,
        0,
        "RE: Don't try too hard",
        "Yasuhiko",
        2,
        11,
        "\0"
        ">You've been lying on the bed for a\0"
        ">while, so it may take time for your\0"
        ">body to adjust. ;-)\0"
        "\0"
        "Don't treat me like an invalid! I'm\0"
        "Orca of the Azure Sea, the Descendent\0"
        "of Fianna! ;-)\0"
        "\0"
        "But I guess you're more famous these\0"
        "days.\0",
        ReMail[356],
        ReMail[357],
    },
    {
        368,
        1,
        0,
        "RE: I am not!",
        "Yasuhiko",
        2,
        10,
        "\0"
        ">It's over already, so I don't really\0"
        ">get it.\0"
        "\0"
        "You're so humble. ;-)\0"
        "People talk about you, you know. The\0"
        "legendary party that saved \"The World.\"\0"
        "The \".hackers\"!\0"
        "\0"
        "\0",
        ReMail[358],
        ReMail[359],
    },
    {
        369,
        1,
        0,
        "RE: Really?",
        "Yasuhiko",
        2,
        12,
        "\0"
        ">That's pretty embarrassing...\0"
        "\0"
        "Yeah, and the player in red, that's the\0"
        "leader. He is like the ultimate player!\0"
        "\0"
        "He's smart and got guts!  His\0"
        "decisiveness when it counts is great!\0"
        "\0"
        "And I told them that you'll never\0"
        "abandon anyone in need.\0"
        "\0",
        ReMail[360],
        ReMail[361],
    },
    {
        370,
        1,
        0,
        "RE: Um...",
        "Yasuhiko",
        2,
        15,
        "\0"
        ">What do you mean by \"I told them\"?\0"
        "\0"
        "Huh? Oh... don't be so picky about\0"
        "the details! :-)\0"
        "\0"
        "Anyway, the Twin Blade type that you\0"
        "have is really popular! Your\0"
        "character's colors are special,\0"
        "though, so they're not exactly the\0"
        "same.\0"
        "\0"
        "Maybe they'll come out with a limited\0"
        "character model that they'll call\0"
        "\".hackers\" or something! :-)\0",
        ReMail[362],
        ReMail[363],
    },
    {
        371,
        0,
        0,
        "RE: It'll pass",
        "Yasuhiko",
        2,
        18,
        "\0"
        ">It's probably like a fad. I'm sure\0"
        ">everyone will forget about it soon.\0"
        "\0"
        "Maybe...\0"
        "\0"
        "...but I won't forget that you worked\0"
        "so hard for the comatose victims.\0"
        "\0"
        "Even if everyone else in \"The World\"\0"
        "has forgotten, I'm not gonna forget\0"
        "about it!\0"
        "\0"
        "OK... that was way too cheesy. :-)\0"
        "\0"
        "\0"
        "\0"
        "\0",
    },
    {
        372,
        0,
        0,
        "Version Update",
        "CC Corporation",
        23,
        20,
        "\0"
        "The system of \"The World\" has been\0"
        "updated to #YVer. 3.65#W. With this\0"
        "update, the following features\0"
        "have been added:\0"
        "\0"
        "Compatibility to Neuro Gloves:\0"
        "The game is now compatible to the\0"
        "new #YNeuro Gloves#W controller.\0"
        "\0"
        "Item Completion:\0"
        "The #YItem Completion#W event, where\0"
        "players collect over 600 types of\0"
        "items have begun.\0"
        "\0"
        "For more details, please see the\0"
        "Version Update Information listed\0"
        "on the BOARD.\0"
        "\0"
        "\0",
    },
    {
        373,
        0,
        0,
        "Apology",
        "CC Corporation",
        23,
        12,
        "\0"
        "With the upgrade to #YVer. 3.02,#W we\0"
        "announced the start of the #YItem\0"
        "#YCompletion#W event, but due to system\0"
        "problems, it has been cancelled.\0"
        "\0"
        "We will let you know as soon as it\0"
        "resumes.\0"
        "\0"
        "We aplogize for any inconveniences\0"
        "this may have caused you.\0"
        "\0",
    },
    {
        374,
        0,
        0,
        "Version Update",
        "CC Corporation",
        23,
        16,
        "\0"
        "The system of \"The World\" has been\0"
        "updated to #YVer. 2.90#W. With this\0"
        "update, the following feature has\0"
        "been added:\0"
        "\0"
        "Flag Race:\0"
        "You can now enjoy #YFlag Race#W within\0"
        "the town with the Grunties you have\0"
        "raised.\0"
        "\0"
        "For more details, please see the\0"
        "Version Update Information listed\0"
        "on the BOARD.\0"
        "\0"
        "\0",
    },
#else
    {
        323,
        0,
        0,
        "Please Help",
        "Terajima Ryoko",
        14,
        9,
        "\0"
        "I heard that there is a very\0"
        "rare item at:\0"
        "#B\x83\xb6 Raging Facing Mirrors Virgin#W.\0"
        "\0"
        "I promise not to be a nuisance.\0"
        "Would you mind accompanying me\0"
        "for the second time?\0"
        "\0",
    },
    {
        324,
        0,
        0,
        "I'm off",
        "BlackRose",
        15,
        8,
        "\0"
        "Looks like there's a cool item at:\0"
        "#B\x83\xb6 Raging Facing Mirrors Virgin#W.\0"
        "Wanna check it out?\0"
        "\0"
        "Lotta things can happen, so don't\0"
        "you wanna get the good items\0"
        "and be prepared?\0",
    },
    {
        325,
        0,
        0,
        "Rebirth",
        "Aura",
        20,
        17,
        "\0"
        "This is my birthplace.\0"
        "\0"
        "This is where my mother was born.\0"
        "And now, another life is about\0"
        "to be born.\0"
        "\0"
        "But at the same time, there is \0"
        "something that wishes to prevent\0"
        "its birth.\0"
        "\0"
        "Only you...\0"
        "\0"
        "Only you will be able to\0"
        "stop the same mistake.\0"
        "\0"
        "#B\x83\xb6 Hidden Beginning Holy Ground#W\0",
    },
#endif
};
