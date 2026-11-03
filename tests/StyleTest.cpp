/*
 * Copyright (c) Meta Platforms, Inc. and affiliates.
 *
 * This source code is licensed under the MIT license found in the
 * LICENSE file in the root directory of this source tree.
 */

#include <gtest/gtest.h>
#include <yoga/style/Style.h>

namespace facebook::yoga {

TEST(Style, computed_padding_is_floored) {
  yoga::Style style;
  style.setPadding(Edge::All, StyleLength::points(-1.0f));
  auto paddingStart = style.computeInlineStartPadding(
      FlexDirection::Row, Direction::LTR, 0.0f /*widthSize*/);
  ASSERT_EQ(paddingStart, 0.0f);
}

TEST(Style, computed_border_is_floored) {
  yoga::Style style;
  style.setBorder(Edge::All, StyleLength::points(-1.0f));
  auto borderStart =
      style.computeInlineStartBorder(FlexDirection::Row, Direction::LTR);
  ASSERT_EQ(borderStart, 0.0f);
}

TEST(Style, computed_gap_is_not_floored) {
  yoga::Style style;
  style.setGap(Gutter::Column, StyleLength::points(-1.0f));
  auto gapBetweenColumns = style.computeGapForAxis(FlexDirection::Row, 0.0);
  ASSERT_EQ(gapBetweenColumns, -1.0f);
}

TEST(Style, undefined_gap_resolves_to_zero) {
  yoga::Style style;
  ASSERT_EQ(style.computeGapForAxis(FlexDirection::Row, YGUndefined), 0.0f);
  ASSERT_EQ(style.computeGapForAxis(FlexDirection::Column, YGUndefined), 0.0f);
}

TEST(Style, negative_percentage_gap) {
  yoga::Style style;
  style.setGap(Gutter::Row, StyleLength::percent(-10.0f));
  ASSERT_EQ(style.computeGapForAxis(FlexDirection::Column, 200.0f), -20.0f);
  ASSERT_EQ(style.computeGapForAxis(FlexDirection::Column, YGUndefined), 0.0f);
}

TEST(Style, computed_margin_is_not_floored) {
  yoga::Style style;
  style.setMargin(Edge::All, StyleLength::points(-1.0f));
  auto marginStart = style.computeInlineStartMargin(
      FlexDirection::Row, Direction::LTR, 0.0f /*widthSize*/);
  ASSERT_EQ(marginStart, -1.0f);
}

} // namespace facebook::yoga
