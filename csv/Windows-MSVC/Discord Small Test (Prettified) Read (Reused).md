
----
### Discord Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 1612.76 | 0.233677 | 467.962ms | 6701 | 40 | 3429.49 | 3962.5 | 0.606187 | 1.5265 | 1(Win) | true |
| Glaze STATISTICAL TIE | 1592.67 | 0.111939 | 463.624ms | 6701 | 80 | 1613.92 | 4012.5 | 0.753296 | 1.54299 | 2(Tie) | true |
| Jsonifier STATISTICAL TIE | 1590.55 | 0.255052 | 458.438ms | 6701 | 4890 | 513513 | 4017.83 | 0.658134 | 1.54445 | 2(Tie) | true |
| simdjson (ondemand) | 1215.23 | 0.872734 | 574.804ms | 6701 | 320 | 674030 | 5258.75 | 0.0949893 | 2.01335 | 4(Loss) | true |
