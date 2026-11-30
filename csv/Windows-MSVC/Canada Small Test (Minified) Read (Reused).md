
----
### Canada Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 654.797 | 0.169505 | 893.912ms | 4630 | 30 | 3919.54 | 6743.33 | 0.491884 | 3.77064 | 1(Win) | true |
| Jsonifier (two-stage) | 593.483 | 0.134409 | 926.64ms | 4630 | 40 | 4000 | 7440 | 0.134228 | 4.15354 | 2(Loss) | true |
| simdjson (ondemand) | 172.54 | 0.441152 | 2841.52ms | 4630 | 160 | 2.03929e+06 | 25591.2 | 0.331045 | 14.3294 | 3(Loss) | true |
| Glaze | 169.235 | 0.47803 | 2922.69ms | 4630 | 320 | 4.97782e+06 | 26090.9 | 0.262994 | 14.6132 | 4(Loss) | true |
