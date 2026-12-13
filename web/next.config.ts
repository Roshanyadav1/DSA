import type { NextConfig } from "next";
import path from "node:path";

const nextConfig: NextConfig = {
  // Content lives one level up (../dsa, ../system-design, ../roadmap) and every
  // page is pre-rendered at build time, so no content files are needed at runtime.
  turbopack: {
    root: path.join(__dirname, ".."),
    rules: {
      "*.css": {
        loaders: ["@tailwindcss/turbopack"],
        as: "*.css",
      },
    },
  },
};

export default nextConfig;
