
----
### Canada Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 5470.11 | 0.15728 | 7657.87ms | 6661989 | 320 | 1.06785e+09 | 1.16147e+06 | 2.26683 | 1(Win) | true |
| Glaze | 3432.95 | 0.311495 | 5981.6ms | 6661897 | 80 | 2.6586e+09 | 1.85068e+06 | 1.49024 | 2(Loss) | true |
| simdjson (reflection) DID NOT CONVERGE | 346.225 | 0.621872 | 5896.11ms | 6661989 | 30 | 3.90675e+11 | 1.83504e+07 | 5.92507 | -(Loss) | false |
