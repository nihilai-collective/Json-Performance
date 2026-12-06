
----
### Canada Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 786.751 | 0.47815 | 5020.67ms | 2251027 | 80 | 1.36177e+10 | 2.72862e+06 | 0.753172 | 1(Win) | true |
| Glaze | 731.316 | 0.626536 | 5485.97ms | 2251027 | 30 | 1.01476e+10 | 2.93546e+06 | 1.77687 | 2(Loss) | true |
| simdjson (reflection) | 703.454 | 0.694526 | 5272.62ms | 2251027 | 30 | 1.34769e+10 | 3.05172e+06 | 0.374414 | 3(Loss) | true |
| Jsonifier (two-stage) | 663.636 | 0.852547 | 5885.61ms | 2251027 | 30 | 2.28171e+10 | 3.23482e+06 | 3.69391 | 4(Loss) | true |
| simdjson (ondemand) | 624.811 | 0.65748 | 6056.54ms | 2251027 | 30 | 1.53091e+10 | 3.43584e+06 | 3.54904 | 5(Loss) | true |
