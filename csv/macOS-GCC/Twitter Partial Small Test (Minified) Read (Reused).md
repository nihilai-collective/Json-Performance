
----
### Twitter Partial Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 3928.34 | 1.28876 | 81.833ms | 2889 | 4890 | 399511 | 701.356 | 2.54881 | 1(Win) | true |
| Jsonifier | 3443.1 | 2.44329 | 82.1709ms | 2889 | 1280 | 489278 | 800.2 | 2.36701 | 2(Loss) | true |
| simdjson (reflection) STATISTICAL TIE | 3177.45 | 1.4112 | 88.4611ms | 2889 | 2560 | 383315 | 867.1 | 1.13133 | 3(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 3065.38 | 1.90838 | 90.409ms | 2889 | 640 | 188293 | 898.8 | 1.39892 | 3(Tie) | true |
| Glaze | 2257.06 | 0.681051 | 129.888ms | 2889 | 4890 | 337968 | 1220.69 | 3.62502 | 5(Loss) | true |
