
----
### Twitter Partial Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Partial%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Partial%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 8904.62 | 0.403986 | 7309.39ms | 631514 | 160 | 1.1945e+07 | 67634.4 | 0.238056 | 0.277859 | 1(Win) | true |
| Jsonifier | 8554.39 | 0.203452 | 7321.89ms | 631514 | 640 | 1.31308e+07 | 70403.4 | 0.0168642 | 0.289266 | 2(Loss) | true |
| simdjson (ondemand) | 4063.07 | 0.287847 | 7763.55ms | 631514 | 160 | 2.91273e+07 | 148228 | 0.0741552 | 0.609163 | 3(Loss) | true |
| Glaze | 3198.99 | 0.349498 | 9663.28ms | 631514 | 80 | 3.46352e+07 | 188265 | 0.250273 | 0.773766 | 4(Loss) | true |
