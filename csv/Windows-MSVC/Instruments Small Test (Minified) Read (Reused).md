
----
### Instruments Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2585.65 | 0.349687 | 189.366ms | 4669 | 4890 | 177328 | 1722.09 | 0.14406 | 1.1631 | 1(Win) | true |
| Glaze | 1587.17 | 0.0798111 | 296.034ms | 4669 | 4890 | 24515.3 | 2805.44 | 0.398769 | 1.90191 | 2(Loss) | true |
| Jsonifier (two-stage) | 1574.07 | 0.0860653 | 300.862ms | 4669 | 4890 | 28984.6 | 2828.79 | 0.0388353 | 1.91747 | 3(Loss) | true |
| simdjson (ondemand) | 984.795 | 0.067892 | 473.562ms | 4669 | 4890 | 46078.9 | 4521.45 | 0.160231 | 3.07254 | 4(Loss) | true |
