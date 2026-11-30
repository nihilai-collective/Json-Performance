
----
### Discord Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1860.9 | 0.512644 | 4792.72ms | 83958 | 640 | 3.11378e+07 | 43026.7 | 0.39118 | 1.32944 | 1(Win) | true |
| Jsonifier (two-stage) | 1735.69 | 0.184636 | 5204.05ms | 83958 | 640 | 4.64295e+06 | 46130.8 | 0.0944111 | 1.42544 | 2(Loss) | true |
| Glaze | 1495.84 | 0.187555 | 6045.45ms | 83958 | 1280 | 1.2901e+07 | 53527.6 | 0.197572 | 1.65418 | 3(Loss) | true |
| simdjson (ondemand) | 1358.77 | 0.222618 | 6566.67ms | 83958 | 640 | 1.10138e+07 | 58927.3 | 0.00556799 | 1.82122 | 4(Loss) | true |
