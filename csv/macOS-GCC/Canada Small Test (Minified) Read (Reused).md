
----
### Canada Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 676.354 | 0.546528 | 745.221ms | 4630 | 640 | 814738 | 6528.4 | 0.299328 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 668.855 | 1.02655 | 875.616ms | 4630 | 160 | 734817 | 6601.6 | 1.47565 | 1(Tie) | true |
| simdjson (reflection) | 632.958 | 1.12841 | 831.319ms | 4630 | 40 | 247861 | 6976 | 0.429975 | 3(Loss) | true |
| Glaze | 567.576 | 0.600526 | 891.389ms | 4630 | 2560 | 5.5875e+06 | 7779.6 | 1.33922 | 4(Loss) | true |
| simdjson (ondemand) | 438.883 | 0.224296 | 1068.45ms | 4630 | 4890 | 2.49011e+06 | 10060.8 | 0.850489 | 5(Loss) | true |
