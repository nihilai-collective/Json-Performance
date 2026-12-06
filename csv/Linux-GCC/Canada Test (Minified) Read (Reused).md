
----
### Canada Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1038.3 | 0.140922 | 7557.49ms | 2251027 | 80 | 6.79153e+08 | 2.06757e+06 | 0.156573 | 2.38446 | 1(Win) | true |
| Glaze | 949.098 | 0.0488953 | 8346.76ms | 2251027 | 80 | 9.78508e+07 | 2.26188e+06 | 0.0125188 | 2.60856 | 2(Loss) | true |
| Jsonifier (two-stage) | 904.031 | 0.0790938 | 8533.36ms | 2251027 | 160 | 5.64416e+08 | 2.37464e+06 | 0.0333737 | 2.7386 | 3(Loss) | true |
| simdjson (ondemand) | 860.021 | 0.0288166 | 8996.98ms | 2251027 | 160 | 8.27847e+07 | 2.49616e+06 | 0.0539691 | 2.8787 | 4(Loss) | true |
| simdjson (reflection) | 858.984 | 0.0254847 | 8893.14ms | 2251027 | 160 | 6.49036e+07 | 2.49917e+06 | 0.0359153 | 2.88222 | 5(Loss) | true |
