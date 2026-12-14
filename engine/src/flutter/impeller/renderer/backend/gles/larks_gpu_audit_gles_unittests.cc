// Copyright 2013 The Flutter Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "impeller/renderer/backend/gles/larks_gpu_audit_gles.h"

#include "flutter/testing/testing.h"
#include "impeller/renderer/backend/gles/test/mock_gles.h"

namespace impeller {
namespace testing {

TEST(LarksGpuAuditGLES, ClassifiesPhysicalPasses) {
  EXPECT_EQ(LarksGpuAuditGLES::ClassifyPass("EntityPass Render Pass"),
            LarksGpuAuditStage::kRootPass);
  EXPECT_EQ(LarksGpuAuditGLES::ClassifyPass("Larks Backdrop Layer Color"),
            LarksGpuAuditStage::kBackdropLayerColor);
  EXPECT_EQ(LarksGpuAuditGLES::ClassifyPass("Larks Backdrop Blur Downsample"),
            LarksGpuAuditStage::kBackdropDownsample);
  EXPECT_EQ(LarksGpuAuditGLES::ClassifyPass("Larks Backdrop Blur Vertical"),
            LarksGpuAuditStage::kBackdropBlurVertical);
  EXPECT_EQ(LarksGpuAuditGLES::ClassifyPass("Larks Backdrop Blur Horizontal"),
            LarksGpuAuditStage::kBackdropBlurHorizontal);
  EXPECT_EQ(LarksGpuAuditGLES::ClassifyPass("EntityPass Layer Color"),
            LarksGpuAuditStage::kOtherPass);
}

TEST(LarksGpuAuditGLES, MockResolvesTimestampMarkerEntryPoint) {
  auto gl = MockGLES::Init();
  EXPECT_TRUE(gl->GetProcTable().QueryCounterEXT.IsAvailable());
}

}  // namespace testing
}  // namespace impeller
