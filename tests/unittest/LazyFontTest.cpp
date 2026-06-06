/*
 * Copyright (C) 2026 The Android Open Source Project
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

#include <com_android_text_flags.h>
#include <flag_macros.h>
#include <gtest/gtest.h>
#include <minikin/Font.h>

#include "BufferUtils.h"
#include "FontTestUtils.h"
#include "FreeTypeMinikinFontForTest.h"

namespace minikin {

TEST_WITH_FLAGS(LazyFontTest, LazyLoadingTest,
                REQUIRES_FLAGS_ENABLED(ACONFIG_FLAG(com::android::text::flags,
                                                    lazy_font_loading2))) {
    auto minikinFont = std::make_shared<FreeTypeMinikinFontForTest>(getTestFontPath("Ascii.ttf"));
    EXPECT_FALSE(minikinFont->isFontDataRequested());

    // Font::Builder should NOT trigger font loading.
    Font::Builder builder(minikinFont);
    builder.setWeight(400).setSlant(FontStyle::Slant::UPRIGHT);
    EXPECT_FALSE(minikinFont->isFontDataRequested());

    // Font::Builder::build() currently triggers loading due to calculateSupportedAxes()
    // in the Font constructor.
    std::shared_ptr<Font> font = builder.build();
    EXPECT_TRUE(minikinFont->isFontDataRequested());
}

TEST_WITH_FLAGS(LazyFontTest, BufferReaderLazyLoadingTest,
                REQUIRES_FLAGS_ENABLED(ACONFIG_FLAG(com::android::text::flags,
                                                    lazy_font_loading2))) {
    FreeTypeMinikinFontForTestFactory::init();
    auto minikinFont = std::make_shared<FreeTypeMinikinFontForTest>(getTestFontPath("Ascii.ttf"));
    std::shared_ptr<Font> original =
            Font::Builder(minikinFont).setWeight(400).setSlant(FontStyle::Slant::UPRIGHT).build();

    std::vector<uint8_t> buffer = writeToBuffer<Font>(*original);
    BufferReader reader(buffer.data());

    // Font(BufferReader*) should NOT trigger font loading because axes are already in the buffer.
    std::shared_ptr<Font> deserialized = std::make_shared<Font>(&reader);
    EXPECT_TRUE(deserialized);

    // baseTypeface() should NOT trigger hb_font initialization.
    // Verify an hb_font is not created by checking that font data is not requested.
    std::shared_ptr<MinikinFont> typeface = deserialized->baseTypeface();
    FreeTypeMinikinFontForTest* ftFont = static_cast<FreeTypeMinikinFontForTest*>(typeface.get());
    EXPECT_FALSE(ftFont->isFontDataRequested());

    // baseFont() creates an hb_font instance which accesses the underlying font data.
    EXPECT_TRUE(deserialized->baseFont());
    EXPECT_TRUE(ftFont->isFontDataRequested());
}

}  // namespace minikin
