
----
### Random Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2249.19 | 0.0500075 | 266.583ms | 5094 | 160 | 186.662 | 2159.89 | 0.0274822 | 1.08708 | 1(Win) | true |
| Jsonifier (two-stage) | 1887.63 | 0.0516773 | 309.789ms | 5094 | 80 | 141.506 | 2573.61 | 0.213735 | 1.29737 | 2(Loss) | true |
| simdjson (ondemand) | 1505.87 | 0.123103 | 379.285ms | 5094 | 40 | 630.869 | 3226.05 | 0.0563441 | 1.62971 | 3(Loss) | true |
| simdjson (reflection) | 1471.32 | 0.134591 | 383.865ms | 5094 | 4890 | 96570 | 3301.81 | 0.161296 | 1.66872 | 4(Loss) | true |
| Glaze | 1406.26 | 0.0647498 | 399.457ms | 5094 | 80 | 400.273 | 3454.57 | 0.0246111 | 1.74683 | 5(Loss) | true |
