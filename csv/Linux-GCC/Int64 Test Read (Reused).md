
----
### Int64 Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Int64%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Int64%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 821.941 | 0.0474732 | 867.029ms | 1313 | 4890 | 2557.73 | 1523.44 | 0.0326687 | 6.3348 | 31.9924 | 6.11653 | 0.00121142 | 0.000115099 | 1.82227e-05 | 1(Win) | true |
| simdjson (ondemand) | 416.198 | 0.051089 | 1016.13ms | 1313 | 40 | 94.5026 | 3008.6 | 0.0144052 | 12.5464 | 53.7548 | 10.6101 | 0.00175171 | 5.71211e-05 | 3.80807e-05 | 2(Loss) | true |
