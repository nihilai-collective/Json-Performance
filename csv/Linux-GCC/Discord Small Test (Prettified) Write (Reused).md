
----
### Discord Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 17809.8 | 0.129591 | 42.1273ms | 7376 | 160 | 41.9173 | 394.969 | 0.00791139 | 0.129376 | 1(Win) | true |
| Glaze | 4391.16 | 0.102145 | 166.35ms | 7376 | 40 | 107.097 | 1601.92 | 0.447964 | 0.55402 | 2(Loss) | true |
| simdjson (reflection) | 525.692 | 0.177988 | 1410.79ms | 7376 | 1280 | 726059 | 13381 | 0.516281 | 4.70004 | 3(Loss) | true |
