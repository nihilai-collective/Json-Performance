
----
### Random Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Random%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Random%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1762.25 | 0.131786 | 535.384ms | 8051 | 4890 | 161217 | 4356.95 | 0.0403324 | 1.71721 | 1(Win) | true |
| Jsonifier (two-stage) | 1508.61 | 0.120494 | 607.925ms | 8051 | 4890 | 183900 | 5089.47 | 0.0456025 | 2.00718 | 2(Loss) | true |
| Glaze | 1258.2 | 0.181013 | 707.011ms | 8051 | 2560 | 312362 | 6102.38 | 0.0837853 | 2.40683 | 3(Loss) | true |
| simdjson (ondemand) | 1110.14 | 0.12182 | 796.341ms | 8051 | 640 | 45431.9 | 6916.25 | 0.171992 | 2.72672 | 4(Loss) | true |
