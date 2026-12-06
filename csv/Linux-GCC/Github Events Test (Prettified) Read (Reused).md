
----
### Github Events Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2903.18 | 0.342984 | 2639.04ms | 65103 | 160 | 860835 | 21385.9 | 0.038124 | 0.851743 | 1(Win) | true |
| simdjson (reflection) | 2512.86 | 0.197324 | 2979.45ms | 65103 | 4890 | 1.16235e+07 | 24707.8 | 0.00999015 | 0.984165 | 2(Loss) | true |
| Jsonifier (two-stage) | 2461.41 | 0.225834 | 2917.93ms | 65103 | 320 | 1.0384e+06 | 25224.2 | 0.219482 | 1.00475 | 3(Loss) | true |
| Glaze | 2005.6 | 0.249788 | 3122.71ms | 65103 | 320 | 1.9134e+06 | 30956.9 | 0.198035 | 1.23343 | 4(Loss) | true |
| simdjson (ondemand) | 1773.65 | 0.062773 | 3958.77ms | 65103 | 4890 | 2.36114e+06 | 35005.3 | 0.166638 | 1.39485 | 5(Loss) | true |
