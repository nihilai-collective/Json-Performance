
----
### Twitter Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 1709.97 | 0.300951 | 5365.12ms | 631514 | 40 | 4.4941e+07 | 352205 | 0.437733 | 1.44771 | 1(Win) | true |
| Jsonifier | 1687.98 | 0.287161 | 5439.12ms | 631514 | 80 | 8.39794e+07 | 356792 | 0.0280354 | 1.46657 | 2(Loss) | true |
| simdjson (ondemand) | 1491.65 | 0.128564 | 5603.5ms | 631514 | 640 | 1.72445e+08 | 403753 | 0.737122 | 1.6596 | 3(Loss) | true |
| Glaze | 1428.75 | 0.289391 | 6097.61ms | 631514 | 80 | 1.19046e+08 | 421528 | 0.41344 | 1.7327 | 4(Loss) | true |
