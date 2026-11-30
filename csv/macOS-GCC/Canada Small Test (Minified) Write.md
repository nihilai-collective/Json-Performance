
----
### Canada Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| simdjson (reflection) | 2142.62 | 1.52943 | 245.156ms | 4630 | 80 | 79472.8 | 2060.8 | 0.311526 | 1(Win) | true |
| Jsonifier | 1772.51 | 0.465672 | 250.871ms | 4630 | 2560 | 344495 | 2491.1 | 1.00146 | 2(Loss) | true |
| Glaze | 1646.11 | 0.374413 | 273.1ms | 4630 | 2560 | 258220 | 2682.4 | 0.592944 | 3(Loss) | true |
