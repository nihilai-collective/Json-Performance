
----
### Marine IK Reverse Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 808.112 | 0.217181 | 683.788ms | 4604 | 2560 | 356459 | 5433.3 | 0.308311 | 1(Win) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 645.922 | 0.23311 | 819.712ms | 4604 | 1280 | 321397 | 6797.6 | 0.129625 | 2(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 644.714 | 0.115735 | 815.927ms | 4604 | 4890 | 303789 | 6810.33 | 0.0651336 | 2(Tie) | true |
| Glaze | 534.339 | 0.15762 | 977.589ms | 4604 | 2560 | 429439 | 8217.1 | 0.340693 | 4(Loss) | true |
| simdjson (ondemand) | 452.615 | 0.102812 | 1109.95ms | 4604 | 4890 | 486416 | 9700.78 | 0.0410145 | 5(Loss) | true |
