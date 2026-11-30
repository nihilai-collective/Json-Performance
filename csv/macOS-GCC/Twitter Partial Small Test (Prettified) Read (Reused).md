
----
### Twitter Partial Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) STATISTICAL TIE | 4082.27 | 1.90246 | 94.2648ms | 3808 | 1280 | 366633 | 889.6 | 0.447628 | 1(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 4062.18 | 1.71327 | 96.5829ms | 3808 | 640 | 150144 | 894 | 1.0186 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 4032.62 | 0.702323 | 96.6751ms | 3808 | 4890 | 195615 | 900.555 | 0.340346 | 1(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 3954.26 | 2.46999 | 96.438ms | 3808 | 640 | 329331 | 918.4 | 0.433651 | 1(Tie) | true |
| Glaze | 2599.55 | 0.637077 | 145.777ms | 3808 | 4890 | 387338 | 1397.01 | 2.53256 | 5(Loss) | true |
