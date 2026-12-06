
----
### Discord Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 14798.1 | 0.0621867 | 50.1217ms | 7376 | 640 | 55.9252 | 475.353 | 0.400068 | 0.15823 | 1(Win) | true |
| Glaze | 4136.12 | 0.092589 | 173.703ms | 7376 | 80 | 198.365 | 1700.7 | 0.212694 | 0.589183 | 2(Loss) | true |
| simdjson (reflection) | 535.55 | 0.0851289 | 1297.24ms | 7376 | 4890 | 611370 | 13134.7 | 0.100742 | 4.61312 | 3(Loss) | true |
