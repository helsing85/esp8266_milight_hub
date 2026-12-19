import React from "react";
import { LightList } from "@/components/light/light-list";
import { ManualControlCard } from "@/components/light/manual-control-card";

export function Dashboard() {
  return (
    <div className="flex flex-row flex-wrap gap-x-4 gap-y-6 items-baseline justify-center">
      <LightList />
      <ManualControlCard />
    </div>
  );
}
