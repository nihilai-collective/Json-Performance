
----
### Twitter Partial Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) STATISTICAL TIE | 8148.06 | 0.402017 | 50.1543ms | 3808 | 40 | 128.421 | 445.7 | 0.149802 | 0.284368 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 8148.06 | 0.645734 | 49.1498ms | 3808 | 30 | 248.493 | 445.7 | 0.0748447 | 0.285811 | 1(Tie) | true |
| simdjson (ondemand) | 7210.48 | 0.641136 | 53.212ms | 3808 | 4890 | 50988.8 | 503.655 | 0.28017 | 0.32357 | 3(Loss) | true |
| Glaze | 3548.76 | 0.362027 | 105.98ms | 3808 | 4890 | 67116.8 | 1023.34 | 0.400591 | 0.678655 | 4(Loss) | true |
