
----
### Discord Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 12070 | 0.24013 | 797.008ms | 7376 | 4890 | 9576.96 | 582.792 | 0.117454 | 0.449786 | 1.51573 | 0.250814 | 0.000145999 | 3.68464e-05 | 1.78548e-05 | 1(Win) | true |
| Glaze | 2857.34 | 0.203216 | 985.217ms | 7376 | 4890 | 122389 | 2461.84 | 0.0655123 | 1.79662 | 4.25231 | 0.667029 | 0.000670083 | 3.04142e-05 | 1.00364e-05 | 2(Loss) | true |
