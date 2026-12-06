
----
### String Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/String%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/String%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1727.88 | 0.601913 | 339.87ms | 4215 | 1280 | 250984 | 2326.4 | 0.137741 | 1(Win) | true |
| Glaze | 1014.27 | 1.29464 | 501.625ms | 4215 | 160 | 421221 | 3963.2 | 0.937245 | 2(Loss) | true |
| simdjson (reflection) | 863.531 | 0.454259 | 585.689ms | 4215 | 1280 | 572344 | 4655 | 0.192967 | 3(Loss) | true |
| simdjson (ondemand) | 702.26 | 0.549981 | 716.57ms | 4215 | 320 | 317135 | 5724 | 0.597388 | 4(Loss) | true |
