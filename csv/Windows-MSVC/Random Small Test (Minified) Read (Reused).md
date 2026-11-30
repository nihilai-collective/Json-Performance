
----
### Random Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Random%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Random%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1370.07 | 0.0759966 | 449.654ms | 5094 | 4890 | 35508.1 | 3545.81 | 0.294726 | 2.20671 | 1(Win) | true |
| Jsonifier (two-stage) | 1028.42 | 0.111282 | 573.161ms | 5094 | 1280 | 35369.8 | 4723.75 | 0.165115 | 2.94393 | 2(Loss) | true |
| Glaze | 974.033 | 0.0586432 | 594.679ms | 5094 | 4890 | 41832.5 | 4987.53 | 0.270525 | 3.10725 | 3(Loss) | true |
| simdjson (ondemand) | 724.266 | 0.172047 | 777.023ms | 5094 | 40 | 5326.92 | 6707.5 | 0.0621581 | 4.17497 | 4(Loss) | true |
