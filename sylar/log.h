#ifndef __SYLAR_LOG_H__
#define __SYLAR_LOG_H__

#include <iostream>
#include <string>
#include <stdint.h>
#include <memory>
#include <list>
#include <sstream>
#include <fstream>
#include <map>
#include <vector>
#include <functional>
#include <memory>

namespace sylar{

//前置声明
class Logger;

class LogEvent{
public:
	typedef std::shared_ptr<LogEvent> ptr;
	LogEvent();

	const char* getFile() const {return m_file;}
	int32_t getLine() const {return m_line;}
	uint32_t getElapse() const {return m_elapse;}
	uint32_t getThreadId() const {return m_threadId;}
	uint32_t getFiberId() const {return m_fiberId;}
	int64_t getTime() const {return m_time;}
	std::string getContent() const {return m_content;}
private:
	const char* m_file = nullptr;
	int32_t m_line = 0;
	uint32_t m_elapse = 0;  //程序启动到现在的毫秒数
	uint32_t m_threadId = 0;
	uint32_t m_fiberId = 0;
	int64_t m_time;
	std::string m_content;
};

//定义日志级别
class LogLevel{
public:
	enum Level{
		UNKNOW = 0,
		DEBUG = 1,
		INFO = 2,
		WARN = 3,
		ERROR = 4,
		FATAL = 5
	};

	static const char* ToString(LogLevel::Level level);
};

//格式化日志输出格式
class LogFormatter{
public:
	typedef std::shared_ptr<LogFormatter> ptr;
	LogFormatter(const std::string& patten);

	std::string format(std::shared_ptr<Logger> logger, LogLevel::Level level, LogEvent::ptr event);
	
public:
	class FormatItem{
	public:
		typedef std::shared_ptr<FormatItem> ptr;
		virtual ~FormatItem() {};
		virtual void format(std::ostream& os, std::shared_ptr<Logger> logger, LogLevel::Level level, LogEvent::ptr event) = 0;
	};

	void init();
private:
	std::string m_pattern;
	std::vector<FormatItem::ptr> m_items;
};

//日志输出地
class LogAppender{
public:
	typedef std::shared_ptr<LogAppender> ptr;
	virtual ~LogAppender(){}
	virtual void log(std::shared_ptr<Logger> logger, LogLevel::Level level , LogEvent::ptr event) = 0;

	void setLogFormatter(LogFormatter::ptr val) {m_formatter = val;}
	LogFormatter::ptr getLogFormatter() {return m_formatter;}
protected:
	LogLevel::Level m_level;
	LogFormatter::ptr m_formatter;
};


//日志器
class Logger : public std::enable_shared_from_this<Logger>{
public:
	typedef std::shared_ptr<Logger> ptr;
	Logger(const std::string& name = "root");
	void log(LogLevel::Level level , LogEvent::ptr event);
	
	void debug(LogEvent::ptr event);
	void info(LogEvent::ptr event);
	void warn(LogEvent::ptr event);
	void error(LogEvent::ptr event);
	void fatal(LogEvent::ptr event);

    void addAppender(LogAppender::ptr appender);
    void delAppender(LogAppender::ptr appender);
    LogLevel::Level getLevel() const { return m_level;}
    void setLevel(LogLevel::Level level) { m_level = level;}
	const std::string& getName() const {return m_name;}
private:
	std::string m_name;
	LogLevel::Level m_level;
	std::list<LogAppender::ptr> m_appenders;
	LogFormatter::ptr m_formatter;
};


//定义输出到控制台的appender
class StdoutLogAppender : public LogAppender{
public:
	std::shared_ptr<StdoutLogAppender> ptr;
	void log(Logger::ptr logger, LogLevel::Level level , LogEvent::ptr event) override;
};

//定义输出到文件的appender
class FileLogAppender : public LogAppender{
public:
	std::shared_ptr<LogAppender> ptr;
	FileLogAppender(const std::string filename);
	void log(Logger::ptr logger, LogLevel::Level level , LogEvent::ptr event) override;
	
	bool reopen();
private:
	std::string m_filename;
	std::ofstream m_filestream;
};






};
#endif
