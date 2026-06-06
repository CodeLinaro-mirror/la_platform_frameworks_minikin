/*
 * Copyright (C) 2014 The Android Open Source Project
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "minikin/Emoji.h"

namespace minikin {

bool isEmoji(uint32_t c) {
    return u_hasBinaryProperty(c, UCHAR_EMOJI);
}

bool isEmojiModifier(uint32_t c) {
    // Emoji modifier are not expected to change, so there's a small change we need to customize
    // this.
    return u_hasBinaryProperty(c, UCHAR_EMOJI_MODIFIER);
}

bool isEmojiBase(uint32_t c) {
    // These two characters were removed from Emoji_Modifier_Base in Emoji 4.0, but we need to keep
    // them as emoji modifier bases since there are fonts and user-generated text out there that
    // treats these as potential emoji bases.
    if (c == 0x1F91D || c == 0x1F93C) {
        return true;
    }

    return u_hasBinaryProperty(c, UCHAR_EMOJI_MODIFIER_BASE);
}

// Characters with default text presentation that have been customized to use the default emoji
// presentation in Android.
static const uint32_t emojiPresentationOverrides[] = {
        0x2600,  // Black Sun with Rays
        0x2601,  // Cloud
        0x260E,  // Black Telephone
        0x261D,  // White Up Pointing Index
        0x263A,  // White Smiling Face
        0x2660,  // Black Spade Suit
        0x2663,  // Black Club Suit
        0x2665,  // Black Heart Suit
        0x2666,  // Black Diamond Suit
        0x270C,  // Victory Hand
        0x2744,  // Snowflake
        0x2764   // Heavy Black Heart
};

static bool isEmojiPresentationOverridden(uint32_t c) {
    for (size_t i = 0;
         i < sizeof(emojiPresentationOverrides) / sizeof(emojiPresentationOverrides[0]); i++) {
        if (emojiPresentationOverrides[i] == c) return true;
    }
    return false;
}

bool isEmojiPresentation(uint32_t c) {
    if (isEmojiPresentationOverridden(c)) {
        return true;
    }
    return u_hasBinaryProperty(c, UCHAR_EMOJI_PRESENTATION);
}

UCharDirection emojiBidiOverride(const void* /* context */, UChar32 c) {
    return u_charDirection(c);
}

}  // namespace minikin
