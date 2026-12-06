
----
### Marine IK Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 653.815 | 0.995983 | 9263.14ms | 1834197 | 30 | 2.13014e+10 | 2.67542e+06 | 0.399157 | 3.78662 | 1(Win) | true |
| Jsonifier (two-stage) | 604.035 | 0.258764 | 5110.3ms | 1834197 | 30 | 1.68459e+09 | 2.8959e+06 | 0.503341 | 4.09868 | 2(Loss) | true |
| simdjson (ondemand) | 205.099 | 0.819112 | 6220.33ms | 1834197 | 40 | 1.95215e+11 | 8.5287e+06 | 1.26053 | 12.0713 | 3(Loss) | true |
| Glaze | 178.591 | 0.702803 | 7133.58ms | 1834197 | 40 | 1.89541e+11 | 9.79462e+06 | 0.940906 | 13.8632 | 4(Loss) | true |
