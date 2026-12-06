
----
### Random Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Random%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Random%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 12486.9 | 0.342722 | 6138.05ms | 837491 | 1280 | 6.15102e+07 | 63962.6 | 1.03272 | 1(Win) | true |
| Glaze | 2834.29 | 0.357771 | 7741.61ms | 837491 | 30 | 3.04931e+07 | 281796 | 0.151639 | 2(Loss) | true |
| simdjson (reflection) | 283.799 | 0.667268 | 8268.99ms | 837491 | 80 | 2.82118e+10 | 2.8143e+06 | 1.14059 | 3(Loss) | true |
