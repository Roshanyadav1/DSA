import type { NextConfig } from "next";

const nextConfig: NextConfig = {
  // Content lives in ./content and every page is pre-rendered at build time.
  turbopack: {
    rules: {
      "*.css": {
        loaders: ["@tailwindcss/turbopack"],
        as: "*.css",
      },
    },
  },
};

export default nextConfig;
