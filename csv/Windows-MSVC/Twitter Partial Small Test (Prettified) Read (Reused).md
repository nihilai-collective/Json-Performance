
----
### Twitter Partial Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) STATISTICAL TIE | 6590.64 | 0.560544 | 60.0441ms | 3808 | 4890 | 46651.6 | 551.022 | 0.471489 | 0.353325 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 6564.57 | 0.633805 | 60.1657ms | 3808 | 4890 | 60117.5 | 553.211 | 0.398357 | 0.357226 | 1(Tie) | true |
| simdjson (ondemand) | 3982.55 | 0.281341 | 96.5605ms | 3808 | 160 | 1053.07 | 911.875 | 0.0685871 | 0.599769 | 3(Loss) | true |
| Glaze | 1828.37 | 0.23258 | 130.999ms | 3808 | 80 | 1707.28 | 1986.25 | 0.563204 | 1.33619 | 4(Loss) | true |
