
----
### Canada Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1112.7 | 0.136827 | 7167.46ms | 2251027 | 40 | 2.78745e+08 | 1.92931e+06 | 0.0493133 | 4.51758 | 24.2525 | 5.06563 | 0.0174678 | 0.0416713 | 0.000640008 | 1(Win) | true |
| Glaze | 1001.31 | 0.0902685 | 7879.12ms | 2251027 | 80 | 2.99631e+08 | 2.14394e+06 | 0.507635 | 5.01432 | 25.3557 | 4.46505 | 0.00901807 | 0.040128 | 0.000113754 | 2(Loss) | true |
| simdjson (reflection) | 987.142 | 0.0916482 | 7914.53ms | 2251027 | 160 | 6.35581e+08 | 2.17471e+06 | 0.0131966 | 5.04733 | 24.1866 | 4.17432 | 0.00907657 | 0.0750685 | 0.00079424 | 3(Loss) | true |
| Jsonifier (two-stage) | 915.22 | 0.055221 | 8461.12ms | 2251027 | 160 | 2.68435e+08 | 2.34561e+06 | 0.443394 | 5.45031 | 26.7911 | 5.41749 | 0.0227859 | 0.0787302 | 0.000365439 | 4(Loss) | true |
| simdjson (ondemand) | 901.215 | 0.0753226 | 8653.63ms | 2251027 | 160 | 5.15081e+08 | 2.38206e+06 | 0.209597 | 5.55801 | 25.8224 | 4.70769 | 0.0111891 | 0.0752937 | 0.000432508 | 5(Loss) | true |
