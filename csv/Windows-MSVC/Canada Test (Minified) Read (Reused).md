
----
### Canada Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 713.683 | 1.83986 | 5468.98ms | 2251027 | 40 | 1.22512e+11 | 3.00798e+06 | 1.38307 | 3.46901 | 1(Win) | true |
| Jsonifier (two-stage) | 668.804 | 0.765717 | 5851.03ms | 2251027 | 80 | 4.83272e+10 | 3.20983e+06 | 1.33228 | 3.70182 | 2(Loss) | true |
| simdjson (ondemand) | 212.101 | 0.26261 | 7632.86ms | 2251027 | 40 | 2.8259e+10 | 1.01213e+07 | 0.517809 | 11.6728 | 3(Loss) | true |
| Glaze | 189.038 | 1.23014 | 8336.81ms | 2251027 | 30 | 5.85452e+11 | 1.13562e+07 | 0.313673 | 13.0968 | 4(Loss) | true |
