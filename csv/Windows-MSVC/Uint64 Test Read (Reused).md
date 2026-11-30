
----
### Uint64 Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Uint64%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Uint64%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1423.08 | 0.163518 | 82.89ms | 1213 | 2560 | 4523.1 | 812.891 | 0.134732 | 2.08727 | 1(Win) | true |
| Glaze | 396.803 | 0.0621019 | 293.318ms | 1213 | 4890 | 16028.4 | 2915.32 | 0.0159229 | 7.52247 | 2(Loss) | true |
| simdjson (ondemand) | 339.769 | 0.112345 | 344.216ms | 1213 | 1280 | 18727 | 3404.69 | 0.00917936 | 8.86095 | 3(Loss) | true |
