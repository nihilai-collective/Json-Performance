
----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 1925.53 | 0.304639 | 5588.43ms | 7351818 | 80 | 9.84352e+09 | 3.64121e+06 | 0.528778 | 1.28575 | 1(Win) | true |
| Jsonifier | 1780.32 | 0.528947 | 5943.09ms | 7351818 | 40 | 1.73571e+10 | 3.93819e+06 | 0.762348 | 1.39065 | 2(Loss) | true |
| simdjson (ondemand) | 749.439 | 1.75097 | 6473.11ms | 7351818 | 30 | 8.04999e+11 | 9.35532e+06 | 0.611256 | 3.30354 | 3(Loss) | true |
| Glaze | 617.965 | 0.905239 | 7894.95ms | 7351818 | 40 | 4.21938e+11 | 1.13457e+07 | 1.05187 | 4.00632 | 4(Loss) | true |
