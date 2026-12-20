import type { ChartTokens } from '../theme';
import ChartGrid from './ChartGrid';
import ChartPanel from './ChartPanel';
import { bandTraces, panelLayout } from './charts';

type ByHorizon = (number | null)[][];  // [response][horizon]

/** One chart per response of a difference between two sets of responses, with its band. */
export default function DifferenceCharts({ responses, units, difference, horizons, horizonUnit, tokens }: {
  responses: string[];
  units: string[];
  difference: { mean: ByHorizon; lower: ByHorizon; upper: ByHorizon };
  horizons: number[];
  horizonUnit: string;
  tokens: ChartTokens;
}) {
  return (
    <ChartGrid>
      {responses.map((responseName, responseIndex) => {
        const band = {
          name: 'Difference',
          center: difference.mean[responseIndex],
          lower: difference.lower[responseIndex],
          upper: difference.upper[responseIndex],
          color: tokens.series[0],
        };
        const layout = panelLayout(tokens, {
          title: responseName,
          xTitle: `Horizon (${horizonUnit})`,
          yTitle: units[responseIndex],
          showLegend: false,
        });
        return <ChartPanel key={responseName} data={bandTraces(horizons, [band], false)} layout={layout} />;
      })}
    </ChartGrid>
  );
}
