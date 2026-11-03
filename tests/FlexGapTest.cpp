/*
 * Copyright (c) Meta Platforms, Inc. and affiliates.
 *
 * This source code is licensed under the MIT license found in the
 * LICENSE file in the root directory of this source tree.
 */

#include <gtest/gtest.h>
#include <yoga/Yoga.h>

// Negative gaps are an Elyx extension to CSS gap semantics.
TEST(FlexGap, gap_negative_value) {
  for (const auto flexDirection :
       {YGFlexDirectionRow,
        YGFlexDirectionRowReverse,
        YGFlexDirectionColumn,
        YGFlexDirectionColumnReverse}) {
    for (const auto direction : {YGDirectionLTR, YGDirectionRTL}) {
      SCOPED_TRACE(flexDirection);
      SCOPED_TRACE(direction);
      const bool row = flexDirection == YGFlexDirectionRow ||
          flexDirection == YGFlexDirectionRowReverse;
      const bool reverse = row ? (flexDirection == YGFlexDirectionRowReverse) !=
              (direction == YGDirectionRTL)
                               : flexDirection == YGFlexDirectionColumnReverse;

      const auto root = YGNodeNew();
      YGNodeStyleSetFlexDirection(root, flexDirection);
      YGNodeStyleSetGap(root, YGGutterAll, -8);

      for (size_t i = 0; i < 4; ++i) {
        const auto child = YGNodeNew();
        YGNodeStyleSetWidth(child, 20);
        YGNodeStyleSetHeight(child, 20);
        YGNodeInsertChild(root, child, i);
      }

      YGNodeCalculateLayout(root, YGUndefined, YGUndefined, direction);

      EXPECT_FLOAT_EQ(row ? 56 : 20, YGNodeLayoutGetWidth(root));
      EXPECT_FLOAT_EQ(row ? 20 : 56, YGNodeLayoutGetHeight(root));
      for (size_t i = 0; i < 4; ++i) {
        const auto child = YGNodeGetChild(root, i);
        const float offset = static_cast<float>(reverse ? 3 - i : i) * 12;
        EXPECT_FLOAT_EQ(row ? offset : 0, YGNodeLayoutGetLeft(child));
        EXPECT_FLOAT_EQ(row ? 0 : offset, YGNodeLayoutGetTop(child));
        EXPECT_FLOAT_EQ(20, YGNodeLayoutGetWidth(child));
        EXPECT_FLOAT_EQ(20, YGNodeLayoutGetHeight(child));
      }

      YGNodeFreeRecursive(root);
    }
  }
}

TEST(FlexGap, negative_gaps_wrap_items_and_overlap_lines) {
  for (const auto flexDirection : {YGFlexDirectionRow, YGFlexDirectionColumn}) {
    SCOPED_TRACE(flexDirection);
    const bool row = flexDirection == YGFlexDirectionRow;
    const auto root = YGNodeNew();
    YGNodeStyleSetFlexDirection(root, flexDirection);
    YGNodeStyleSetFlexWrap(root, YGWrapWrap);
    YGNodeStyleSetGap(root, row ? YGGutterColumn : YGGutterRow, -8);
    YGNodeStyleSetGap(root, row ? YGGutterRow : YGGutterColumn, -4);
    if (row) {
      YGNodeStyleSetWidth(root, 32);
    } else {
      YGNodeStyleSetHeight(root, 32);
    }

    for (size_t i = 0; i < 4; ++i) {
      const auto child = YGNodeNew();
      YGNodeStyleSetWidth(child, 20);
      YGNodeStyleSetHeight(child, 20);
      YGNodeInsertChild(root, child, i);
    }

    YGNodeCalculateLayout(root, YGUndefined, YGUndefined, YGDirectionLTR);

    EXPECT_FLOAT_EQ(row ? 32 : 36, YGNodeLayoutGetWidth(root));
    EXPECT_FLOAT_EQ(row ? 36 : 32, YGNodeLayoutGetHeight(root));
    for (size_t i = 0; i < 4; ++i) {
      const auto child = YGNodeGetChild(root, i);
      const float mainOffset = static_cast<float>(i % 2) * 12;
      const float crossOffset = static_cast<float>(i / 2) * 16;
      EXPECT_FLOAT_EQ(
          row ? mainOffset : crossOffset, YGNodeLayoutGetLeft(child));
      EXPECT_FLOAT_EQ(
          row ? crossOffset : mainOffset, YGNodeLayoutGetTop(child));
      EXPECT_FLOAT_EQ(20, YGNodeLayoutGetWidth(child));
      EXPECT_FLOAT_EQ(20, YGNodeLayoutGetHeight(child));
    }

    YGNodeFreeRecursive(root);
  }
}

TEST(FlexGap, negative_gap_participates_in_flex_sizing) {
  for (const bool grow : {false, true}) {
    SCOPED_TRACE(grow);
    const auto root = YGNodeNew();
    YGNodeStyleSetFlexDirection(root, YGFlexDirectionRow);
    YGNodeStyleSetWidth(root, grow ? 100 : 70);
    YGNodeStyleSetHeight(root, 20);
    YGNodeStyleSetGap(root, YGGutterColumn, -10);

    for (size_t i = 0; i < 3; ++i) {
      const auto child = YGNodeNew();
      YGNodeStyleSetWidth(child, grow ? 20 : 40);
      YGNodeStyleSetFlexGrow(child, grow ? 1 : 0);
      YGNodeStyleSetFlexShrink(child, grow ? 0 : 1);
      YGNodeInsertChild(root, child, i);
    }

    YGNodeCalculateLayout(root, YGUndefined, YGUndefined, YGDirectionLTR);

    const float childWidth = grow ? 40 : 30;
    for (size_t i = 0; i < 3; ++i) {
      const auto child = YGNodeGetChild(root, i);
      EXPECT_FLOAT_EQ(childWidth, YGNodeLayoutGetWidth(child));
      EXPECT_FLOAT_EQ(
          static_cast<float>(i) * (childWidth - 10),
          YGNodeLayoutGetLeft(child));
    }

    YGNodeFreeRecursive(root);
  }
}

TEST(FlexGap, negative_gap_does_not_add_outer_spacing) {
  const auto root = YGNodeNew();
  YGNodeStyleSetFlexDirection(root, YGFlexDirectionRow);
  YGNodeStyleSetGap(root, YGGutterAll, -8);
  YGNodeStyleSetPadding(root, YGEdgeAll, 10);

  const auto child = YGNodeNew();
  YGNodeStyleSetWidth(child, 20);
  YGNodeStyleSetHeight(child, 20);
  YGNodeInsertChild(root, child, 0);

  YGNodeCalculateLayout(root, YGUndefined, YGUndefined, YGDirectionLTR);

  EXPECT_FLOAT_EQ(40, YGNodeLayoutGetWidth(root));
  EXPECT_FLOAT_EQ(40, YGNodeLayoutGetHeight(root));
  EXPECT_FLOAT_EQ(10, YGNodeLayoutGetLeft(child));
  EXPECT_FLOAT_EQ(10, YGNodeLayoutGetTop(child));

  YGNodeFreeRecursive(root);
}
