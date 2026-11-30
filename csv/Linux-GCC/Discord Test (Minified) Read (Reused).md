
----
### Discord Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3043.64 | 0.340537 | 2112.34ms | 56369 | 160 | 578819 | 17662.3 | 0.245753 | 0.812201 | 1(Win) | true |
| Jsonifier (two-stage) | 2394.9 | 0.0521115 | 2574.75ms | 56369 | 30 | 4104.82 | 22446.7 | 0.101677 | 1.03251 | 2(Loss) | true |
| Glaze | 2050.79 | 0.181141 | 3066.86ms | 56369 | 320 | 721477 | 26213.2 | 0.49879 | 1.20603 | 3(Loss) | true |
| simdjson (reflection) | 1951.32 | 0.136077 | 3106.71ms | 56369 | 640 | 899447 | 27549.4 | 0.172573 | 1.26755 | 4(Loss) | true |
| simdjson (ondemand) | 1792.28 | 0.327026 | 3466.66ms | 56369 | 80 | 769700 | 29994 | 0.0260954 | 1.38015 | 5(Loss) | true |
