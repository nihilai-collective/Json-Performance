
----
### Random Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Random%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Random%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 13405.8 | 0.457927 | 6045.68ms | 837491 | 1280 | 9.52754e+07 | 59578.4 | 0.357238 | 1(Win) | true |
| Glaze | 2732.74 | 0.170193 | 7969.18ms | 837491 | 320 | 7.9177e+07 | 292269 | 1.34799 | 2(Loss) | true |
| simdjson (reflection) | 310.573 | 0.539652 | 8164.86ms | 837491 | 160 | 3.08164e+10 | 2.57168e+06 | 0.616655 | 3(Loss) | true |
