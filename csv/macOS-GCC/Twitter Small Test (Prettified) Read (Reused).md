
----
### Twitter Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2665.48 | 0.555019 | 157.665ms | 3808 | 4890 | 279620 | 1362.45 | 0.463619 | 1(Win) | true |
| Jsonifier (two-stage) | 2512.83 | 0.510581 | 163.472ms | 3808 | 4890 | 266261 | 1445.22 | 1.39714 | 2(Loss) | true |
| Glaze | 2363.86 | 0.677865 | 172.441ms | 3808 | 2560 | 277638 | 1536.3 | 0.691661 | 3(Loss) | true |
| simdjson (reflection) | 1798.53 | 0.379304 | 213.168ms | 3808 | 2560 | 150167 | 2019.2 | 0.039604 | 4(Loss) | true |
| simdjson (ondemand) | 1410.66 | 1.5812 | 270.726ms | 3808 | 320 | 530243 | 2574.4 | 0.374298 | 5(Loss) | true |
