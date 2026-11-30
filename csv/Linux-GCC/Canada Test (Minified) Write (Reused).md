
----
### Canada Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1395.23 | 0.142301 | 8996.39ms | 2090326 | 80 | 3.30707e+08 | 1.42879e+06 | 0.335899 | 1.77442 | 1(Win) | true |
| Glaze | 1352.43 | 0.107078 | 9633.89ms | 2090234 | 30 | 7.47287e+07 | 1.47395e+06 | 0.434738 | 1.83057 | 2(Loss) | true |
| simdjson (reflection) | 1184.08 | 0.153524 | 5310.93ms | 2090326 | 40 | 2.67225e+08 | 1.68357e+06 | 0.0574406 | 2.09083 | 3(Loss) | true |
