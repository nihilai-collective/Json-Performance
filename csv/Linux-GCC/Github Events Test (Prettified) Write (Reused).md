
----
### Github Events Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 16957.2 | 0.329871 | 458.77ms | 78778 | 640 | 136700 | 4430.48 | 0.206916 | 0.145094 | 1(Win) | true |
| Glaze | 5862.65 | 0.0497459 | 1289.98ms | 78778 | 30 | 1219.15 | 12814.8 | 0.20792 | 0.421352 | 2(Loss) | true |
| simdjson (reflection) | 656.31 | 0.217375 | 5849.69ms | 78778 | 160 | 9.90674e+06 | 114471 | 0.308785 | 3.77096 | 3(Loss) | true |
