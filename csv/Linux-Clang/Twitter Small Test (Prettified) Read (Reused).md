
----
### Twitter Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3134.2 | 0.149834 | 126.483ms | 3808 | 30 | 90.4241 | 1158.7 | 0.141162 | 0.771271 | 1(Win) | true |
| Jsonifier (two-stage) | 2668.98 | 0.318569 | 146.098ms | 3808 | 30 | 563.678 | 1360.67 | 0.00489932 | 0.908316 | 2(Loss) | true |
| Glaze | 2317.89 | 0.11079 | 168.858ms | 3808 | 30 | 90.392 | 1566.77 | 0.294463 | 1.04917 | 3(Loss) | true |
| simdjson (ondemand) | 1297.54 | 0.363164 | 284.229ms | 3808 | 2560 | 264483 | 2798.83 | 0.67249 | 1.88822 | 4(Loss) | true |
