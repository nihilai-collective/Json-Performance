
----
### Random Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 17520.2 | 0.103408 | 5370.29ms | 837491 | 30 | 66667.5 | 45587.1 | 0.0256586 | 0.28857 | 0.891403 | 0.108573 | 6.02594e-05 | 0.0161064 | 0.000384402 | 1(Win) | true |
| Glaze | 4846.23 | 0.0421607 | 8892.63ms | 837491 | 2560 | 1.23597e+07 | 164807 | 0.055546 | 1.03386 | 4.43648 | 0.7302 | 0.00583992 | 0.0587631 | 5.69549e-05 | 2(Loss) | true |
| simdjson (reflection) | 526.71 | 0.633946 | 9612.17ms | 837491 | 80 | 7.39284e+09 | 1.51638e+06 | 0.00191323 | 9.52937 | 37.1826 | 7.10467 | 0.0243012 | 0.351868 | 0.0046598 | 3(Loss) | true |
