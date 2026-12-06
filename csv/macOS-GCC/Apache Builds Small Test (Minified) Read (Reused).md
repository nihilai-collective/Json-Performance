
----
### Apache Builds Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2276.5 | 0.596269 | 140.939ms | 2632 | 2560 | 110652 | 1102.6 | 0 | 1(Win) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 2014.5 | 1.38996 | 155.75ms | 2632 | 640 | 191963 | 1246 | 0.613695 | 2(Tie) | true |
| Glaze STATISTICAL TIE | 1980.8 | 0.997685 | 166.446ms | 2632 | 1280 | 204591 | 1267.2 | 0.158078 | 2(Tie) | true |
| simdjson (reflection) | 1505.38 | 0.811161 | 199.86ms | 2632 | 1280 | 234155 | 1667.4 | 0.0119933 | 4(Loss) | true |
| simdjson (ondemand) | 1431.53 | 0.396992 | 205.643ms | 2632 | 4890 | 236942 | 1753.42 | 0.292671 | 5(Loss) | true |
