
----
### Twitter Partial Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) STATISTICAL TIE | 4253.8 | 1.07369 | 67.4788ms | 2889 | 4890 | 236488 | 647.696 | 0.107528 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 4250.02 | 1.07132 | 67.5251ms | 2889 | 4890 | 235863 | 648.272 | 0.398262 | 1(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 3773.7 | 0.892491 | 76.694ms | 2889 | 4890 | 207624 | 730.097 | 0.518144 | 3(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 3684.85 | 1.18542 | 78.379ms | 2889 | 2560 | 201113 | 747.7 | 0.226848 | 3(Tie) | true |
| Glaze | 2610 | 0.373453 | 107.766ms | 2889 | 4890 | 75997 | 1055.62 | 0.0927078 | 5(Loss) | true |
