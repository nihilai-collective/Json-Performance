
----
### Discord Small Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1073.23 | 0.0304764 | 1344.12ms | 6701 | 2560 | 8430.66 | 5954.52 | 0.00888323 | 4.82092 | 21.2685 | 4.12297 | 0.0048541 | 4.62268e-05 | 2.15103e-05 | 1(Win) | true |
| simdjson (ondemand) | 327.286 | 0.124088 | 2718.49ms | 6701 | 30 | 17611.9 | 19526 | 0.00973158 | 15.7851 | 82.3616 | 15.7776 | 0.0335671 | 0.000228822 | 0.000194001 | 2(Loss) | true |
