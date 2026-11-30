
----
### Twitter Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2046.97 | 0.224709 | 9322.44ms | 631514 | 160 | 6.9937e+07 | 294220 | 0.0973859 | 1.20935 | 1(Win) | true |
| Jsonifier (two-stage) | 1684.7 | 0.284086 | 5112.85ms | 631514 | 80 | 8.25101e+07 | 357486 | 0.209707 | 1.46944 | 2(Loss) | true |
| Glaze | 1598.85 | 0.175661 | 5373.47ms | 631514 | 160 | 7.00521e+07 | 376681 | 0.0785856 | 1.54835 | 3(Loss) | true |
| simdjson (ondemand) | 1515.73 | 0.0937668 | 5555.69ms | 631514 | 640 | 8.88383e+07 | 397339 | 0.0975008 | 1.63327 | 4(Loss) | true |
