import Plotly from 'plotly.js-dist-min';
import createPlotlyComponent from 'react-plotly.js/factory';

/** react-plotly.js bound to the minified Plotly bundle. */
const Plot = createPlotlyComponent(Plotly);
export default Plot;
