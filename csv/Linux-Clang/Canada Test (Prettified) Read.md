
----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 17718.5 | 0.150378 | 7577.44ms | 5373214 | 80 | 1.51311e+07 | 289205 | 0.182934 | 0.284946 | 1.4283 | 0.0692394 | 0.000951414 | 0.0195671 | 9.00299e-07 | 1(Win) | true |
| simdjson (stage-1) | 15449 | 0.0338239 | 8672.21ms | 5373214 | 320 | 4.02778e+06 | 331691 | 0.00665202 | 0.332881 | 1.41698 | 0.0578111 | 0.000962983 | 0.0196029 | 7.50656e-06 | 2(Loss) | true |
