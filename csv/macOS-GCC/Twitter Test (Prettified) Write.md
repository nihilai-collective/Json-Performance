
----
### Twitter Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 18127.4 | 0.107175 | 3786.47ms | 716365 | 1280 | 2.08832e+06 | 37687.6 | 0.0890746 | 1(Win) | true |
| Glaze | 3806.18 | 0.160404 | 9357.92ms | 716365 | 1280 | 1.06104e+08 | 179492 | 0.00178278 | 2(Loss) | true |
| simdjson (reflection) | 438.778 | 0.123708 | 9959.98ms | 716365 | 320 | 1.1872e+09 | 1.557e+06 | 0.714639 | 3(Loss) | true |
