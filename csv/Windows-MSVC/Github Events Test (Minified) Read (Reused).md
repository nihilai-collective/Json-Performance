
----
### Github Events Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1603.99 | 0.275276 | 4018.54ms | 53331 | 640 | 4.87606e+06 | 31708.6 | 0.451931 | 1.54193 | 1(Win) | true |
| Jsonifier (two-stage) | 1239.05 | 0.13948 | 4932.79ms | 53331 | 2560 | 8.39166e+06 | 41048 | 0.0478899 | 1.99653 | 2(Loss) | true |
| Glaze | 1220.67 | 0.105894 | 5038.09ms | 53331 | 4890 | 9.51955e+06 | 41665.9 | 0.77156 | 2.02672 | 3(Loss) | true |
| simdjson (ondemand) | 776.681 | 0.204255 | 7346.07ms | 53331 | 4890 | 8.74842e+07 | 65484.3 | 0.479562 | 3.18629 | 4(Loss) | true |
