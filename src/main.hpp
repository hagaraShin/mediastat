#pragma once
#include <boost/asio.hpp>
#include <boost/filesystem.hpp>
#include <boost/json/value.hpp>
#include <boost/thread.hpp>
#include <mutex>
#include <shared_mutex>
#include <string>
#include <unordered_set>
#include <vector>

class Stats : public std::enable_shared_from_this<Stats> {
public:
  Stats(boost::filesystem::path workdir, boost::asio::io_context &io,
        unsigned long long interval);
  void write(std::ostream &out);
  void read_new();
  void schedule();
  void first_run();
  void run();
  void write_string(std::string &out);
  std::shared_lock<std::shared_mutex> read_lock();
  std::unique_lock<std::shared_mutex> write_lock();

private:
  boost::asio::steady_timer timer;
  boost::filesystem::path workdir;
  std::vector<std::string> video, audio, images;
  void push_path(boost::filesystem::path p);
  unsigned long long seconds;
  std::shared_mutex lock_;
  boost::json::value res_json;
};

const std::unordered_set<std::string> video_extensions{
    ".3gp",  ".3gpp", ".3g2",  ".3gpp2", ".m4s",  ".mj2",  ".mjp2", ".mp4",
    ".mpg4", ".m4v",  ".mpeg", ".mpg",   ".mpe",  ".m1v",  ".m2v",  ".ogv",
    ".mov",  ".qt",   ".uvh",  ".uvvh",  ".uvm",  ".uvvm", ".uvu",  ".uvvu",
    ".uvp",  ".uvvp", ".uvs",  ".uvvs",  ".uvv",  ".uvvv", ".dvb",  ".fvt",
    ".mxu",  ".m4u",  ".pyv",  ".nim",   ".bik",  ".bk2",  ".smk",  ".smpg",
    ".s11",  ".s14",  ".sswf", ".ssw",   ".smov", ".smo",  ".s1q",  ".yt",
    ".viv",  ".webm", ".axv",  ".flv",   ".fxm",  ".mkv",  ".mk3d", ".asx",
    ".wm",   ".wmv",  ".wmx",  ".wvx",   ".avi",  ".movie"};
const std::unordered_set<std::string> audio_extensions{
    ".726",  ".adts", ".aac",       ".ass",       ".ac3",       ".amr",
    ".awb",  ".acn",  ".aal",       ".atx",       ".at3",       ".aa3",
    ".omg",  ".au",   ".snd",       ".dls",       ".evc",       ".evb",
    ".enw",  ".evw",  ".lbc",       ".l16",       ".mhas",      ".mxmf",
    ".m4a",  ".mp3",  ".mpga",      ".mp1",       ".mp2",       ".oga",
    ".ogg",  ".opus", ".spx",       ".sid",       ".psid",      ".qcp",
    ".smv",  ".sofa", ".loas",      ".xhe",       ".koz",       ".uva",
    ".uvva", ".eol",  ".mlp",       ".dtshd",     ".plj",       ".lvp",
    ".pya",  ".vbk",  ".ecelp4800", ".ecelp7470", ".ecelp9600", ".multitrack",
    ".rip",  ".smp3", ".smp",       ".s1m",       ".mid",       ".midi",
    ".kar",  ".aif",  ".aiff",      ".aifc",      ".axa",       ".flac",
    ".mka",  ".ult",  ".m15",       ".mtm",       ".669",       ".med",
    ".m3u",  ".wax",  ".wma",       ".ram",       ".rm",        ".ra",
    ".s3m",  ".stm",  ".wav"};
const std::unordered_set<std::string> image_extensions{
    ".exr",  ".avci",  ".avcs", ".avif", ".hif",  ".bmp",  ".dib",  ".cgm",
    ".drle", ".dpx",   ".emf",  ".fits", ".fit",  ".fts",  ".heic", ".heics",
    ".heif", ".heifs", ".hej2", ".hsj2", ".gif",  ".ief",  ".jls",  ".jp2",
    ".jpg2", ".jph",   ".jhc",  ".jpg",  ".jpeg", ".jpe",  ".jfif", ".jpm",
    ".jpgm", ".jpx",   ".jpf",  ".jxl",  ".jxr",  ".jxra", ".jxrs", ".jxs",
    ".jxsc", ".jxsi",  ".jxss", ".ktx",  ".ktx2", ".png",  ".btif", ".btf",
    ".pti",  ".svg",   ".svgz", ".t38",  ".tiff", ".tif",  ".tfx",  ".psd",
    ".azv",  ".uvi",   ".uvvi", ".uvg",  ".uvvg", ".djvu", ".djv",  ".dwg",
    ".dxf",  ".fbs",   ".fpx",  ".fst",  ".mmr",  ".rlc",  ".pgb",  ".ico",
    ".apng", ".mdi",   ".b16",  ".hdr",  ".rgbe", ".xyze", ".spng", ".spn",
    ".s1n",  ".sgif",  ".sgi",  ".s1g",  ".sjpg", ".sjp",  ".s1j",  ".tap",
    ".vtf",  ".wbmp",  ".xif",  ".pcx",  ".wmf",  ".webp", ".ras",  ".pnm",
    ".pbm",  ".pgm",   ".ppm",  ".rgb",  ".tga",  ".xbm",  ".xpm",  ".xwd"};
