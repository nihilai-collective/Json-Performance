
----
### Int64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Int64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Int64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3016.25 | 0.0479987 | 49.6715ms | 1313 | 640 | 25.4117 | 415.142 | 0.00414032 | 0.769714 | 1(Win) | true |
| simdjson (reflection) | 2450.18 | 0.0755864 | 60.379ms | 1313 | 320 | 47.7495 | 511.053 | 0.129189 | 0.958878 | 2(Loss) | true |
| Glaze | 1342.43 | 0.123759 | 101.196ms | 1313 | 30 | 39.9782 | 932.767 | 0.039325 | 1.79528 | 3(Loss) | true |
