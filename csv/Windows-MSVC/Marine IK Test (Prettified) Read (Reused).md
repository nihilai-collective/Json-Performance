
----
### Marine IK Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2303.27 | 0.848438 | 5174.75ms | 7351818 | 40 | 2.66808e+10 | 3.04403e+06 | 0.158993 | 1.07486 | 1(Win) | true |
| Jsonifier | 2222.01 | 0.34917 | 5360.76ms | 7351818 | 80 | 9.71096e+09 | 3.15537e+06 | 0.404555 | 1.11421 | 2(Loss) | true |
| simdjson (ondemand) | 843.338 | 0.502147 | 6188.57ms | 7351818 | 40 | 6.9712e+10 | 8.31368e+06 | 0.496589 | 2.93564 | 3(Loss) | true |
| Glaze | 666.032 | 1.73501 | 7613.14ms | 7351818 | 30 | 1.00075e+12 | 1.05269e+07 | 2.47143 | 3.71726 | 4(Loss) | true |
