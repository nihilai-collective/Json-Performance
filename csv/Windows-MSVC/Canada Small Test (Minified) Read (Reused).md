
----
### Canada Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 616.638 | 0.293617 | 897.16ms | 4630 | 320 | 141454 | 7160.62 | 0.0786164 | 3.99676 | 1(Win) | true |
| Jsonifier (two-stage) | 583.484 | 0.13703 | 952.158ms | 4630 | 40 | 4301.28 | 7567.5 | 0.0110132 | 4.22892 | 2(Loss) | true |
| Glaze | 166.959 | 0.093737 | 2922.11ms | 4630 | 30 | 18436.8 | 26446.7 | 0.290734 | 14.8073 | 3(Loss) | true |
| simdjson (ondemand) | 164.539 | 0.379736 | 2817.94ms | 4630 | 320 | 3.32305e+06 | 26835.6 | 0.654039 | 15.0308 | 4(Loss) | true |
