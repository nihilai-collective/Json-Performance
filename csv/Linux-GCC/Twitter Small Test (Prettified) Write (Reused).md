
----
### Twitter Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 17267.4 | 0.351499 | 26.2004ms | 4300 | 80 | 55.7467 | 237.488 | 0.0684715 | 0.126503 | 1(Win) | true |
| Glaze | 4516.78 | 0.0323232 | 94.937ms | 4300 | 640 | 55.1174 | 907.903 | 0.219461 | 0.531771 | 2(Loss) | true |
| simdjson (reflection) | 580.628 | 0.122706 | 712.949ms | 4300 | 30 | 2253.18 | 7062.7 | 0.0854983 | 4.24746 | 3(Loss) | true |
