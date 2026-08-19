/*
 * Copyright (c) Meta Platforms, Inc. and affiliates.
 *
 * This source code is licensed under the MIT license found in the root
 * directory of this source tree.
 */

#include <gtest/gtest.h>
#include <yoga/Yoga.h>

TEST(YogaTest, percentage_cross_axis_child_resolves_after_auto_parent_size) {
  YGNodeRef root = YGNodeNew();
  YGNodeStyleSetWidth(root, 300);
  YGNodeStyleSetHeight(root, 300);
  YGNodeStyleSetFlexDirection(root, YGFlexDirectionColumn);
  YGNodeStyleSetAlignItems(root, YGAlignFlexStart);

  YGNodeRef autoParent = YGNodeNew();
  YGNodeStyleSetHeight(autoParent, 138);
  YGNodeStyleSetFlexDirection(autoParent, YGFlexDirectionColumn);
  YGNodeStyleSetAlignItems(autoParent, YGAlignFlexStart);
  YGNodeInsertChild(root, autoParent, 0);

  YGNodeRef fixedChild = YGNodeNew();
  YGNodeStyleSetWidth(fixedChild, 300);
  YGNodeStyleSetHeight(fixedChild, 52);
  YGNodeInsertChild(autoParent, fixedChild, 0);

  YGNodeRef percentChild = YGNodeNew();
  YGNodeStyleSetWidthPercent(percentChild, 100);
  YGNodeStyleSetHeight(percentChild, 31);
  YGNodeInsertChild(autoParent, percentChild, 1);

  YGNodeCalculateLayout(root, YGUndefined, YGUndefined, YGDirectionLTR);

  ASSERT_FLOAT_EQ(300, YGNodeLayoutGetWidth(autoParent));
  ASSERT_FLOAT_EQ(300, YGNodeLayoutGetWidth(percentChild));

  YGNodeFreeRecursive(root);
}

TEST(YogaTest, percentage_cross_axis_child_can_be_partial_auto_parent) {
  YGNodeRef root = YGNodeNew();
  YGNodeStyleSetWidth(root, 300);
  YGNodeStyleSetHeight(root, 300);
  YGNodeStyleSetFlexDirection(root, YGFlexDirectionColumn);
  YGNodeStyleSetAlignItems(root, YGAlignFlexStart);

  YGNodeRef autoParent = YGNodeNew();
  YGNodeStyleSetHeight(autoParent, 138);
  YGNodeStyleSetFlexDirection(autoParent, YGFlexDirectionColumn);
  YGNodeStyleSetAlignItems(autoParent, YGAlignFlexStart);
  YGNodeInsertChild(root, autoParent, 0);

  YGNodeRef fixedChild = YGNodeNew();
  YGNodeStyleSetWidth(fixedChild, 300);
  YGNodeStyleSetHeight(fixedChild, 52);
  YGNodeInsertChild(autoParent, fixedChild, 0);

  YGNodeRef percentChild = YGNodeNew();
  YGNodeStyleSetWidthPercent(percentChild, 50);
  YGNodeStyleSetHeight(percentChild, 31);
  YGNodeInsertChild(autoParent, percentChild, 1);

  YGNodeCalculateLayout(root, YGUndefined, YGUndefined, YGDirectionLTR);

  ASSERT_FLOAT_EQ(300, YGNodeLayoutGetWidth(autoParent));
  ASSERT_FLOAT_EQ(150, YGNodeLayoutGetWidth(percentChild));

  YGNodeFreeRecursive(root);
}

TEST(YogaTest, percentage_cross_axis_child_can_overflow_auto_parent) {
  YGNodeRef root = YGNodeNew();
  YGNodeStyleSetWidth(root, 300);
  YGNodeStyleSetHeight(root, 300);
  YGNodeStyleSetFlexDirection(root, YGFlexDirectionColumn);
  YGNodeStyleSetAlignItems(root, YGAlignFlexStart);

  YGNodeRef autoParent = YGNodeNew();
  YGNodeStyleSetHeight(autoParent, 138);
  YGNodeStyleSetFlexDirection(autoParent, YGFlexDirectionColumn);
  YGNodeStyleSetAlignItems(autoParent, YGAlignFlexStart);
  YGNodeInsertChild(root, autoParent, 0);

  YGNodeRef fixedChild = YGNodeNew();
  YGNodeStyleSetWidth(fixedChild, 100);
  YGNodeStyleSetHeight(fixedChild, 52);
  YGNodeInsertChild(autoParent, fixedChild, 0);

  YGNodeRef percentChild = YGNodeNew();
  YGNodeStyleSetWidthPercent(percentChild, 150);
  YGNodeStyleSetHeight(percentChild, 31);
  YGNodeInsertChild(autoParent, percentChild, 1);

  YGNodeCalculateLayout(root, YGUndefined, YGUndefined, YGDirectionLTR);

  ASSERT_FLOAT_EQ(100, YGNodeLayoutGetWidth(autoParent));
  ASSERT_FLOAT_EQ(150, YGNodeLayoutGetWidth(percentChild));

  YGNodeFreeRecursive(root);
}
