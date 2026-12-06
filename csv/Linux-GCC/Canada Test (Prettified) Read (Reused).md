
----
### Canada Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2496.18 | 0.10503 | 7596.67ms | 5373214 | 80 | 3.71907e+08 | 2.05286e+06 | 0.0427404 | 2.02574 | 10.0794 | 1.84319 | 0.00506922 | 0.0505722 | 0.000707242 | 1(Win) | true |
| simdjson (ondemand) | 2269.12 | 0.093193 | 8207.38ms | 5373214 | 80 | 3.54332e+08 | 2.25828e+06 | 0.0540308 | 2.22379 | 11.2507 | 1.77018 | 0.00515833 | 0.0512296 | 0.00102317 | 2(Loss) | true |
