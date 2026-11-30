
----
### Google Maps Response Stream Reverse Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Stream%20Reverse%20Test%20%28NDJSON%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 796.465 | 0.149601 | 7924.7ms | 4203059 | 40 | 2.26739e+09 | 5.03268e+06 | 0.0667958 | 6.32824 | 27.6541 | 5.53907 | 0.0254724 | 0.0890062 | 0.0162254 | 1(Win) | true |
| simdjson (ondemand) | 731.608 | 0.0820702 | 8615.4ms | 4203059 | 40 | 8.08735e+08 | 5.47882e+06 | 0.144858 | 6.90231 | 28.4131 | 5.06738 | 0.0312721 | 0.0874026 | 0.0047079 | 2(Loss) | true |
