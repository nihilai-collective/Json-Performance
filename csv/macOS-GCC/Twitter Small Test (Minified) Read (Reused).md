
----
### Twitter Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2754.89 | 0.212785 | 116.417ms | 2889 | 2560 | 11593.3 | 1000.1 | 0.250601 | 1(Win) | true |
| Glaze STATISTICAL TIE | 2377.19 | 1.00497 | 130.819ms | 2889 | 1280 | 173655 | 1159 | 0.051742 | 2(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 2326.92 | 0.490172 | 134.243ms | 2889 | 4890 | 164717 | 1184.04 | 0.15558 | 2(Tie) | true |
| simdjson (reflection) | 1595.56 | 0.398168 | 189.557ms | 2889 | 4890 | 231159 | 1726.77 | 0.0330051 | 4(Loss) | true |
| simdjson (ondemand) | 1229.22 | 0.562189 | 237.58ms | 2889 | 1280 | 203242 | 2241.4 | 0.349212 | 5(Loss) | true |
