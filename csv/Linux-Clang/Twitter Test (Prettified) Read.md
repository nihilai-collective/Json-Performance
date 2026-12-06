
----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| simdjson (ondemand) | 3138.06 | 0.164161 | 5116.75ms | 631514 | 320 | 3.1764e+07 | 191921 | 0.0874093 | 1.62318 | 6.0659 | 0.897025 | 0.00527327 | 0.00382168 | 2.39801e-05 | 1(Win) | true |
| Jsonifier (generic) | 2786.42 | 0.103872 | 5735.61ms | 631514 | 640 | 3.22591e+07 | 216141 | 0.220184 | 1.83479 | 6.0007 | 1.00807 | 0.0112625 | 0.00142022 | 1.46325e-05 | 2(Loss) | true |
