
----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 17744.7 | 0.0327225 | 7562.63ms | 5373214 | 320 | 2.8574e+06 | 288778 | 0.00404198 | 0.285047 | 1.36205 | 0.0692389 | 0.00104397 | 0.0195684 | 8.74709e-07 | 1(Win) | true |
| simdjson (stage-1) | 15984.8 | 0.0322508 | 8389.13ms | 5373214 | 640 | 6.84095e+06 | 320573 | 0.0548561 | 0.320505 | 1.59979 | 0.0578118 | 0.00092078 | 0.0196044 | 1.60926e-06 | 2(Loss) | true |
