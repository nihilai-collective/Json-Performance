
----
### Discord Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2124.77 | 0.206438 | 268.786ms | 4857 | 80 | 1620.25 | 2180 | 0 | 1.41888 | 1(Win) | true |
| Glaze | 1773 | 0.0710081 | 304.975ms | 4857 | 4890 | 16828.4 | 2612.52 | 0.654487 | 1.70235 | 2(Loss) | true |
| Jsonifier (two-stage) | 1389.6 | 0.262613 | 378.84ms | 4857 | 30 | 2298.85 | 3333.33 | 0.0999001 | 2.17638 | 3(Loss) | true |
| simdjson (ondemand) | 1090.78 | 0.0970687 | 465.899ms | 4857 | 2560 | 43496.8 | 4246.48 | 0.057065 | 2.77329 | 4(Loss) | true |
