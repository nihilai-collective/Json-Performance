
----
### Random Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Random%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Random%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 17770.8 | 0.091067 | 4691ms | 837491 | 4890 | 8.19176e+06 | 44944.1 | 0.17519 | 1(Win) | true |
| Glaze | 2824.56 | 0.365756 | 7215.93ms | 837491 | 640 | 6.84578e+08 | 282768 | 0.430038 | 2(Loss) | true |
| simdjson (reflection) | 352.801 | 0.312081 | 7423.54ms | 837491 | 80 | 3.99322e+09 | 2.26386e+06 | 2.97511 | 3(Loss) | true |
