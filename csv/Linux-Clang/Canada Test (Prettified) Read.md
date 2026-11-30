
----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 17844.1 | 0.0353287 | 7567.3ms | 5373214 | 1280 | 1.31748e+07 | 287170 | 0.24018 | 0.282562 | 1.42439 | 0.0692394 | 0.000943151 | 0.0195675 | 4.23396e-06 | 1(Win) | true |
| simdjson (stage-1) | 15264.6 | 0.0297098 | 8761.35ms | 5373214 | 640 | 6.36615e+06 | 335698 | 0.0750829 | 0.331739 | 1.41698 | 0.0578111 | 0.00094219 | 0.0196058 | 5.67078e-06 | 2(Loss) | true |
