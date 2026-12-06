
----
### Instruments Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 3141.64 | 0.111365 | 3581.38ms | 108313 | 1280 | 1.71616e+06 | 32879.4 | 0.168211 | 1(Win) | true |
| Jsonifier (two-stage) | 2035.68 | 0.215804 | 5461.08ms | 108313 | 160 | 1.91859e+06 | 50742.4 | 0.113644 | 2(Loss) | true |
| Glaze | 1785.65 | 0.0514927 | 6097.8ms | 108313 | 4890 | 4.33882e+06 | 57847.6 | 0.0239025 | 3(Loss) | true |
| simdjson (reflection) STATISTICAL TIE | 1188.92 | 0.81047 | 8563.4ms | 108313 | 160 | 7.93323e+07 | 86881.6 | 0.0534346 | 4(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 1186.85 | 0.136005 | 9154.29ms | 108313 | 4890 | 6.85161e+07 | 87033.3 | 0.487813 | 4(Tie) | true |
