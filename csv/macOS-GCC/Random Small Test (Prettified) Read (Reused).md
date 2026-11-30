
----
### Random Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Random%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Random%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 1707.34 | 2.40564 | 539.741ms | 8051 | 30 | 351107 | 4497.07 | 1.31086 | 1(Win) | true |
| Jsonifier | 1567.54 | 2.601 | 576.696ms | 8051 | 30 | 486925 | 4898.13 | 1.59292 | 2(Loss) | true |
| Glaze | 1485 | 0.387831 | 657.114ms | 8051 | 640 | 257344 | 5170.4 | 0.716846 | 3(Loss) | true |
| simdjson (reflection) | 1247.97 | 0.959558 | 675.999ms | 8051 | 1280 | 4.46109e+06 | 6152.4 | 0.872246 | 4(Loss) | true |
| simdjson (ondemand) | 1063.97 | 1.51645 | 810.974ms | 8051 | 640 | 7.66434e+06 | 7216.4 | 1.46794 | 5(Loss) | true |
