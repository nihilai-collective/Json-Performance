
----
### Github Events Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Glaze | 1538.71 | 0.407238 | 161.256ms | 2158 | 80 | 2373.42 | 1337.5 | 0.187266 | 1.57303 | 1(Win) | true |
| Jsonifier | 1505.65 | 0.203378 | 165.542ms | 2158 | 320 | 2472.96 | 1366.88 | 0.364465 | 1.60822 | 2(Loss) | true |
| Jsonifier (two-stage) | 1496.07 | 0.194381 | 164.078ms | 2158 | 320 | 2288.01 | 1375.62 | 0.0909504 | 1.61677 | 3(Loss) | true |
| simdjson (ondemand) | 965.078 | 0.122973 | 235.797ms | 2158 | 320 | 2200.63 | 2132.5 | 0.589623 | 2.52845 | 4(Loss) | true |
