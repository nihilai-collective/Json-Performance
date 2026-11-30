
----
### Github Events Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1716.94 | 0.0561912 | 3666.55ms | 53331 | 4890 | 1.35486e+06 | 29622.7 | 0.0494883 | 1.76842 | 1(Win) | true |
| Glaze | 1586.97 | 0.232201 | 3927.5ms | 53331 | 80 | 443036 | 32048.8 | 0.0194977 | 1.91371 | 2(Loss) | true |
| Jsonifier (two-stage) | 1368.26 | 0.0568888 | 4432.62ms | 53331 | 2560 | 1.14477e+06 | 37171.6 | 0.000420349 | 2.21986 | 3(Loss) | true |
| simdjson (ondemand) | 982.498 | 0.120322 | 5787.45ms | 53331 | 640 | 2.48292e+06 | 51766.4 | 0.052245 | 3.09205 | 4(Loss) | true |
